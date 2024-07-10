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
  // print "Usage: " program_name "
  std::cerr << "Usage: " << program_name <<
    " <path_to_job_file> [<num_threads>]" << std::endl;
}

int receiveStates(std::vector<SimulationInfo_t>& simulationInfo);

int main(int argc, char *argv[]) {
  if (argc < 2) {
    print_usage(argv[0]);
    return 1;
  }
  // Determinar el número de hilos a utilizar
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
  // Marcar el tiempo de inicio del programa
  auto program_start_time = std::chrono::high_resolution_clock::now();
  // Inicializar MPI
  if (MPI_Init(&argc, &argv) != MPI_SUCCESS) {
    std::cerr << "Error: Unable to initialize MPI." << std::endl;
    return EXIT_FAILURE;
  }
  // Obtener el número de procesos y el rango del proceso actual
  int process_count, process_number;
  MPI_Comm_size(MPI_COMM_WORLD, &process_count);
  MPI_Comm_rank(MPI_COMM_WORLD, &process_number);
  // Verificar que haya al menos dos procesos
  if (process_count < 2) {
    if (process_number == 0) {
      std::cerr << "Error: At least two processes are needed" << std::endl;
    }
    MPI_Finalize();
    return EXIT_FAILURE;
  }
  // Leer el archivo de trabajo y almacenar la información de las simulaciones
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
  // Serializar la información de las simulaciones para transmitirla
  std::vector<char> buffer;
  if (process_number == 0) {
    buffer = serialize_simulation_info(simulationInfo);
  }
  // Difundir el tamaño del buffer a todos los procesos
  int buffer_size = buffer.size();
  MPI_Bcast(&buffer_size, 1, MPI_INT, 0, MPI_COMM_WORLD);
  if (process_number != 0) {
    buffer.resize(buffer_size);
  }
  // Difundir el contenido del buffer a todos los procesos
  MPI_Bcast(buffer.data(), buffer_size, MPI_BYTE, 0, MPI_COMM_WORLD);
  // Deserializar la información de las simulaciones en los procesos receptores
  if (process_number != 0) {
    simulationInfo = deserialize_simulation_info(buffer);
  }
  // Calcular la distribución de simulaciones por proceso
  int total_simulations = simulationInfo.size();
  int simulations_per_process = (total_simulations + process_count - 1) /
    process_count;
  int start_index = process_number * simulations_per_process;
  int end_index = std::min(start_index + simulations_per_process,
    total_simulations);
  // Variables para registrar mensajes y errores
  bool all_simulations_success = true;
  std::vector<std::string> output_messages(total_simulations);
  std::vector<std::string> error_messages(total_simulations);
  // Paralelizar la preparación de simulaciones usando OpenMP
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
  // El proceso principal (0) recibe estados de otros procesos
  // y escribe el informe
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
    // Otros procesos envían sus estados al proceso principal
    for (int i = start_index; i < end_index; ++i) {
      if (MPI_Send(&simulationInfo[i].state, 1, MPI_UINT64_T, 0, 0,
        MPI_COMM_WORLD) != MPI_SUCCESS) {
        std::cerr << "Error: Unable to send state count." << std::endl;
        all_simulations_success = false;
      }
    }
  }
  // Sincronizar todos los procesos
  MPI_Barrier(MPI_COMM_WORLD);
  // Calcular y reducir el tiempo total de ejecución
  auto program_end_time = std::chrono::high_resolution_clock::now();
  std::chrono::duration<double> program_duration = program_end_time -
    program_start_time;
  double local_duration = program_duration.count();
  double total_duration;

  MPI_Reduce(&local_duration, &total_duration, 1, MPI_DOUBLE, MPI_MAX, 0,
    MPI_COMM_WORLD);
  // Imprimir el tiempo de ejecución y los mensajes si es el proceso principal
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
  // Finalizar MPI
  MPI_Finalize();
  return EXIT_SUCCESS;
}

int receiveStates(std::vector<SimulationInfo_t>& simulationInfo) {
  // declaracion de variables
  int total_simulations = simulationInfo.size();
  int process_count;
  MPI_Comm_size(MPI_COMM_WORLD, &process_count);
  // Calcular cuántas simulaciones se asignan a cada proceso
  int simulations_per_process = (total_simulations + process_count - 1) /
    process_count;
  int error = EXIT_SUCCESS;
  // Para cada proceso fuente desde 1 hasta process_count - 1
  for (int source = 1; source < process_count; ++source) {
    // Calcular el índice de inicio y fin de las simulaciones
    // asignadas a este proceso
    int start_index = source * simulations_per_process;
    int end_index = std::min(start_index + simulations_per_process,
      total_simulations);
    for (int i = start_index; i < end_index; ++i) {
      // Recibir el estado de la simulación del proceso fuente
      if (MPI_Recv(&simulationInfo[i].state, 1, MPI_UINT64_T, source, 0,
        MPI_COMM_WORLD, MPI_STATUS_IGNORE) != MPI_SUCCESS) {
        // Si hay un error al recibir, imprimir un mensaje de error
        std::cerr << "Error: Unable to receive state count from process "
          << source << std::endl;
        error = EXIT_FAILURE;
      }
    }
  }
  return error;
}
