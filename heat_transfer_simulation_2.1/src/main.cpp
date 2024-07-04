#include <iostream>
#include <vector>
#include "heatSimulation.hpp"

void print_usage(const char* program_name) {
  std::cerr << "Usage: " << program_name << " <path_to_job_file>" << std::endl;
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    print_usage(argv[0]);
    return EXIT_FAILURE;
  }

  std::string workFilePath = argv[1];
  std::vector<SimulationInfo> simulationInfo;

  std::cout << "Opening file: " << workFilePath << std::endl;

  // Leer archivo de trabajo
  if (read_work_file(workFilePath, simulationInfo) == EXIT_FAILURE) {
    std::cerr << "Failed to read work file: " << workFilePath << std::endl;
    return EXIT_FAILURE;
  }

  bool all_simulations_success = true;

  // Preparar y ejecutar cada simulación
  for (auto& info : simulationInfo) {
    std::cout << "Preparing simulation for: " << info.binary << std::endl;
    if (prepare_simulation(info) != EXIT_SUCCESS) {
      std::cerr << "Failed to prepare simulation for: " << info.binary << std::endl;
      all_simulations_success = false;
    }
  }

  // Escribir reporte de simulación
  if (write_report_file(simulationInfo) == EXIT_FAILURE) {
    std::cerr << "Failed to write simulation report" << std::endl;
    return EXIT_FAILURE;
  }

  if (all_simulations_success) {
    std::cout << "All simulations completed successfully." << std::endl;
  } else {
    std::cerr << "Some simulations failed. Check the logs for more details." << std::endl;
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
