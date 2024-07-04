#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <vector>
#include <string>

#include "heatSimulation.hpp"

// Function to format time
std::string format_time(const time_t seconds) {
  char text[48];  // YYYY/MM/DD hh:mm:ss
  const std::tm& gmt = * std::gmtime(&seconds);
  snprintf(text, sizeof(text), "%04d/%02d/%02d\t%02d:%02d:%02d",
    gmt.tm_year + 1900, gmt.tm_mon + 1, gmt.tm_mday, gmt.tm_hour, gmt.tm_min,
      gmt.tm_sec);
  return text;
}

// Function to read the work file
int read_work_file(const std::string& filePath,
  std::vector<SimulationInfo>& simulationInfo) {
  std::ifstream inputFile(filePath);

  if (!inputFile) {
    std::cerr << "error opening input file." << std::endl;
    return EXIT_FAILURE;
  }

  size_t lastSlashPos = filePath.rfind("/");
  std::string line;
  while (std::getline(inputFile, line)) {
    SimulationInfo info;
    info.directory = filePath.substr(0, lastSlashPos + 1);

    if (parse_line(info, line)) {
      simulationInfo.push_back(info);
    }
  }

  return EXIT_SUCCESS;
}

// Function to parse a line of the text file
bool parse_line(SimulationInfo& simulationInfo, const std::string& line) {
  std::istringstream ss(line);
  std::vector<std::string> fields;
  std::string field;

  while (ss >> field) {
    fields.push_back(field);
  }

  if (fields.size() != 5) {
    std::cerr << "error: Line does not have 5 fields." << std::endl;
    return false;
  }

  simulationInfo.path = simulationInfo.directory + fields[0];
  simulationInfo.binary = fields[0];
  simulationInfo.time = std::stod(fields[1]);
  simulationInfo.thermalDiffusivity = std::stod(fields[2]);
  simulationInfo.dimensions = std::stod(fields[3]);
  simulationInfo.epsilon = std::stod(fields[4]);

  return true;
}

// Function to read the plate data from a binary file
int read_plate(SimulationInfo& simulationInfo) {
  std::string path = simulationInfo.path;
  std::ifstream file(path, std::ios::binary);

  if (!file) {
    std::cerr << "error: Could not read plate " << path << std::endl;
    return EXIT_FAILURE;
  }

  file.read(reinterpret_cast<char*>(&simulationInfo.rows), sizeof(size_t));
  file.read(reinterpret_cast<char*>(&simulationInfo.columns), sizeof(size_t));

  std::vector<std::vector<double>> tempMatrix(simulationInfo.rows,
    std::vector<double>(simulationInfo.columns));

  for (size_t i = 0; i < simulationInfo.rows; ++i) {
    for (size_t j = 0; j < simulationInfo.columns; ++j) {
      file.read(reinterpret_cast<char*>(&tempMatrix[i][j]), sizeof(double));
    }
  }

  file.close();

  simulationInfo.currentPlate = tempMatrix;
  simulationInfo.previousPlate = tempMatrix;

  return EXIT_SUCCESS;
}

// esto sera como le main 
int prepare_simulation(SimulationInfo& SimulationInfo) {
  SimulationInfo.rows = 0;
  SimulationInfo.columns = 0;
  SimulationInfo.currentPlate.clear();
  SimulationInfo.previousPlate.clear();

  if (read_plate(SimulationInfo) != EXIT_SUCCESS) {
    // imprimir error de lectura despues
    return EXIT_FAILURE;
  }
  
  // TODO empezar la simulacion de calor
  
  // TODO escribir en el archivo 

  return EXIT_SUCCESS;

}

int64_t start_simulation(SimulationInfo& simulationInfo) {

}

void calculate_temperature(size_t row, size_t col,
  SimulationInfo& simulationInfo) {

}

bool is_temperature_equilibrated(const SimulationInfo& simulationInfo) {

}

void copy_future_to_previous(SimulationInfo& simulationInfo) {

}