// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo,
// Isabella Rodriguez>

#include <omp.h>
#include <iostream>
#include <vector>
#include <sstream>
#include <chrono>

#include "heatSimulation.hpp"

void print_usage(const char* program_name) {
  // print "Usage: " program_name "
  std::cerr << "Usage: " << program_name <<
    " <path_to_job_file> [<num_threads>]" << std::endl;
}

int main(int argc, char *argv[]) {
  // if argc != 2 and argc != 3 do
  if (argc != 2 && argc != 3) {
    print_usage(argv[0]);
    return EXIT_FAILURE;
  }
  // vector of SimulationInfo_t simulationInfo
  std::vector<SimulationInfo_t> simulationInfo;
  std::string workFilePath = argv[1];
  // declare numThreads
  size_t numThreads;

  if (argc == 3) {
    numThreads = strtoll(argv[2], nullptr, 10);
  } else {
    numThreads = omp_get_max_threads();
  }
  // print "Opening file: " workFilePath
  std::cout << "Opening file: " << workFilePath << std::endl;
  // if read_work_file(workFilePath, simulationInfo) == EXIT_FAILURE do
  if (read_work_file(workFilePath, simulationInfo) == EXIT_FAILURE) {
    // print "Failed to read work file: " workFilePath
    std::cerr << "Failed to read work file: " << workFilePath << std::endl;
    return EXIT_FAILURE;
  }
  // start_time = current time
  auto start_time = std::chrono::high_resolution_clock::now();

  bool all_simulations_success = true;
  // vector of string output_messages of size simulationInfo.size
  std::vector<std::string> output_messages(simulationInfo.size());
  // vector of string error_messages of size simulationInfo.size
  std::vector<std::string> error_messages(simulationInfo.size());
  // declare pragma omp
  #pragma omp parallel for schedule(dynamic) num_threads(numThreads) \
    default(none) shared(simulationInfo, all_simulations_success, \
    output_messages, error_messages)
  for (size_t i = 0; i < simulationInfo.size(); ++i) {
    std::stringstream ss;
    ss << "Preparing simulation for: " << simulationInfo[i].binary << std::endl;
    output_messages[i] = ss.str();

    if (prepare_simulation(simulationInfo[i]) != EXIT_SUCCESS) {
      std::stringstream ss_err;
      ss_err << "Failed to prepare simulation for: " <<
        simulationInfo[i].binary << std::endl;
      error_messages[i] = ss_err.str();
      all_simulations_success = false;
    }
  }

  // Print collected messages outside the parallel region
  for (const auto& message : output_messages) {
    std::cout << message;
  }
  for (const auto& error_message : error_messages) {
    if (!error_message.empty()) {
      std::cerr << error_message;
    }
  }
  // if write_report_file(simulationInfo) == EXIT_FAILURE do
  if (write_report_file(simulationInfo) == EXIT_FAILURE) {
    std::cerr << "Failed to write simulation report" << std::endl;
    return EXIT_FAILURE;
  }
  // end_time = current time
  auto end_time = std::chrono::high_resolution_clock::now();
  std::chrono::duration<double> duration = end_time - start_time;
  // print "Total execution time: " duration.count() " seconds."
  std::cout << "Total execution time: " << duration.count() << " seconds." <<
    std::endl;
  // if all_simulations_success do
  if (all_simulations_success) {
    std::cout << "All simulations completed successfully." << std::endl;
  } else {
    std::cerr << "Some simulations failed. Check the logs for more details." <<
      std::endl;
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}


