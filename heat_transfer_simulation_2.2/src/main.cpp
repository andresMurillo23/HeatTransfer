// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo,
// Isabella Rodriguez>
#include <mpi.h>
#include <omp.h>
#include <cstdlib>
#include <thread>
#include <iostream>
#include <vector>
#include <sstream>
#include <chrono>
#include "heatSimulation.hpp"

void print_usage(const char* program_name) {
  std::cerr << "Usage: " << program_name <<
    " <path_to_job_file> [<num_threads>]" << std::endl;
}

int receiveStates(std::vector<SimulationInfo_t>& simulationInfo);

int main(int argc, char *argv[]) {
  if (argc < 2) {
    print_usage(argv[0]);
    return 1;
  }

  size_t numThreads;
  if (argc >= 3) {
    numThreads = strtoll(argv[2], nullptr, 10);
    if (numThreads <= 0) {
      std::cerr << "Error: Number of threads must be greater than 0." <<
        std::endl;
      return EXIT_FAILURE;
    }
  } else {
    numThreads = std::thread::hardware_concurrency();
    if (numThreads == 0) {
      std::cerr << "Warning: Unable to det the num of hardware threads" <<
        std::endl;
      numThreads = 1;
    }
  }

  auto program_start_time = std::chrono::high_resolution_clock::now();

  if (MPI_Init(&argc, &argv) != MPI_SUCCESS) {
    std::cerr << "Error: Unable to initialize MPI." << std::endl;
    return EXIT_FAILURE;
  }

  int process_count, process_number;
  MPI_Comm_size(MPI_COMM_WORLD, &process_count);
  MPI_Comm_rank(MPI_COMM_WORLD, &process_number);

  if (process_count < 2) {
    if (process_number == 0) {
      std::cerr << "Error: At least two processes are needed" << std::endl;
    }
    MPI_Finalize();
    return EXIT_FAILURE;
  }

  std::vector<SimulationInfo_t> simulationInfo;
  if (process_number == 0) {
    std::string workFilePath = argv[1];
    if (read_work_file(workFilePath, simulationInfo) == EXIT_FAILURE) {
      std::cerr << "Error: Failed to read work file: " << workFilePath <<
        std::endl;
      MPI_Finalize();
      return EXIT_FAILURE;
    }
  }

  std::vector<char> buffer;
  if (process_number == 0) {
    buffer = serialize_simulation_info(simulationInfo);
  }

  int buffer_size = buffer.size();
  MPI_Bcast(&buffer_size, 1, MPI_INT, 0, MPI_COMM_WORLD);
  if (process_number != 0) {
    buffer.resize(buffer_size);
  }

  MPI_Bcast(buffer.data(), buffer_size, MPI_BYTE, 0, MPI_COMM_WORLD);

  if (process_number != 0) {
    simulationInfo = deserialize_simulation_info(buffer);
  }

  int total_simulations = simulationInfo.size();
  int simulations_per_process = (total_simulations + process_count - 1) /
    process_count;
  int start_index = process_number * simulations_per_process;
  int end_index = std::min(start_index + simulations_per_process,
    total_simulations);

  bool all_simulations_success = true;
  std::vector<std::string> output_messages(total_simulations);
  std::vector<std::string> error_messages(total_simulations);

  #pragma omp parallel for schedule(dynamic) num_threads(numThreads) \
    default(none) shared(simulationInfo, start_index, end_index, \
    output_messages, error_messages, all_simulations_success) \
    firstprivate(process_number)
  for (int i = start_index; i < end_index; ++i) {
    std::stringstream ss;
    ss << "Process " << process_number << " preparing simulation for: " <<
      simulationInfo[i].binary;
    #pragma omp critical
    output_messages[i] = ss.str();

    if (prepare_simulation(simulationInfo[i]) != EXIT_SUCCESS) {
      std::stringstream ss_err;
      ss_err << "Process " << process_number <<
        " failed to prepare simulation for: " << simulationInfo[i].binary;
      #pragma omp critical
      error_messages[i] = ss_err.str();
      all_simulations_success = false;
    }
  }

  if (process_number == 0) {
    if (receiveStates(simulationInfo) == EXIT_FAILURE) {
      all_simulations_success = false;
    }
    if (write_report_file(simulationInfo) == EXIT_FAILURE) {
      std::cerr << "Error: Failed to write simulation report." << std::endl;
      MPI_Finalize();
      return EXIT_FAILURE;
    }
  } else {
    for (int i = start_index; i < end_index; ++i) {
      if (MPI_Send(&simulationInfo[i].state, 1, MPI_UINT64_T, 0, 0,
        MPI_COMM_WORLD) != MPI_SUCCESS) {
        std::cerr << "Error: Unable to send state count." << std::endl;
        all_simulations_success = false;
      }
    }
  }

  MPI_Barrier(MPI_COMM_WORLD);

  auto program_end_time = std::chrono::high_resolution_clock::now();
  std::chrono::duration<double> program_duration = program_end_time -
    program_start_time;
  double local_duration = program_duration.count();
  double total_duration;

  MPI_Reduce(&local_duration, &total_duration, 1, MPI_DOUBLE, MPI_MAX, 0,
    MPI_COMM_WORLD);

  if (process_number == 0) {
    std::cout << "Total execution time: " << total_duration <<
      " seconds." << std::endl;

    // Print collected messages outside the parallel region
    for (const auto& message : output_messages) {
      if (!message.empty()) {
        std::cout << message << std::endl;
      }
    }
    for (const auto& error_message : error_messages) {
      if (!error_message.empty()) {
        std::cerr << error_message << std::endl;
      }
    }

    if (all_simulations_success) {
      std::cout << "All simulations completed successfully." << std::endl;
    } else {
      std::cerr << "Some simulations failed. Check the logs for more details."
        << std::endl;
      return EXIT_FAILURE;
    }
  }

  MPI_Finalize();
  return EXIT_SUCCESS;
}

int receiveStates(std::vector<SimulationInfo_t>& simulationInfo) {
  int total_simulations = simulationInfo.size();
  int process_count;
  MPI_Comm_size(MPI_COMM_WORLD, &process_count);

  int simulations_per_process = (total_simulations + process_count - 1) /
    process_count;
  int error = EXIT_SUCCESS;

  for (int source = 1; source < process_count; ++source) {
    int start_index = source * simulations_per_process;
    int end_index = std::min(start_index + simulations_per_process,
      total_simulations);
    for (int i = start_index; i < end_index; ++i) {
      if (MPI_Recv(&simulationInfo[i].state, 1, MPI_UINT64_T, source, 0,
        MPI_COMM_WORLD, MPI_STATUS_IGNORE) != MPI_SUCCESS) {
        std::cerr << "Error: Unable to receive state count from process "
          << source << std::endl;
        error = EXIT_FAILURE;
      }
    }
  }
  return error;
}
