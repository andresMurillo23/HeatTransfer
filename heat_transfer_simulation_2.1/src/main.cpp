#include <iostream>
#include <vector>
#include "heatSimulation.hpp"
// main provisional solo para probar que la lectura de archicos se haga correctamente
int main(int argc, char* argv[]) {
  if (argc != 2) {
    std::cerr << "Usage: " << argv[0] << " <path_to_job_file>" << std::endl;
    return EXIT_FAILURE;
  }

  std::string workFilePath = argv[1];
  std::vector<SimulationInfo> simulationInfo;

  std::cout << "Trying to open file: " << workFilePath << std::endl;

  // Leer archivo de trabajo
  if (read_work_file(workFilePath, simulationInfo) == EXIT_FAILURE) {
    std::cerr << "Failed to read work file" << std::endl;
    return EXIT_FAILURE;
  }

  // Leer datos de placa para cada simulación
  for (size_t i = 0; i < simulationInfo.size(); ++i) {
    if (read_plate(simulationInfo[i]) == EXIT_FAILURE) {
      std::cerr << "Failed to read plate data for simulation: " << simulationInfo[i].binary << std::endl;
      return EXIT_FAILURE;
    }
  }

  // Mostrar información leída
  for (const auto& info : simulationInfo) {
    std::cout << "Simulation: " << info.binary << std::endl;
    std::cout << "Time: " << info.time << std::endl;
    std::cout << "Thermal Diffusivity: " << info.thermalDiffusivity << std::endl;
    std::cout << "Dimensions: " << info.dimensions << std::endl;
    std::cout << "Epsilon: " << info.epsilon << std::endl;
    std::cout << "State: " << info.state << std::endl;
    std::cout << "Rows: " << info.rows << std::endl;
    std::cout << "Columns: " << info.columns << std::endl;
    std::cout << "Current Plate Data (first 5 values): " << std::endl;

    for (size_t r = 0; r < std::min(info.rows, static_cast<size_t>(5)); ++r) {
      for (size_t c = 0; c < std::min(info.columns, static_cast<size_t>(5)); ++c) {
        std::cout << info.currentPlate[r][c] << " ";
      }
      std::cout << std::endl;
    }

    std::cout << "---------------------------------------------" << std::endl;
  }

  return EXIT_SUCCESS;
}
