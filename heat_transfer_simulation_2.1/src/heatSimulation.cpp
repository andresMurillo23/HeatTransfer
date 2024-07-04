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
  snprintf(text, sizeof(text), "%04d/%02d/%02d\t%02d:%02d\t%02d",
    gmt.tm_year + 1900, gmt.tm_mon + 1, gmt.tm_mday, gmt.tm_hour, gmt.tm_min,
    gmt.tm_sec);
  return text;
}

// Function to read the work file
int read_work_file(const std::string& filePath, std::vector<SimulationInfo>& simulationInfo) {
  std::ifstream inputFile(filePath);

  if (!inputFile) {
    std::cerr << "Error opening input file: " << filePath << std::endl;
    return EXIT_FAILURE;
  }

  size_t lastSlashPos = filePath.rfind("/");
  std::string line;
  while (std::getline(inputFile, line)) {
    SimulationInfo info;
    info.directory = filePath.substr(0, lastSlashPos + 1);

    if (parse_line(info, line)) {
      simulationInfo.push_back(info);
    } else {
      std::cerr << "Error parsing line: " << line << std::endl;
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
    std::cerr << "Error: Line does not have 5 fields." << std::endl;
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
  std::ifstream file(simulationInfo.path, std::ios::binary);

  if (!file) {
    std::cerr << "Error: Could not read plate " << simulationInfo.path << std::endl;
    return EXIT_FAILURE;
  }

  file.read(reinterpret_cast<char*>(&simulationInfo.rows), sizeof(size_t));
  file.read(reinterpret_cast<char*>(&simulationInfo.columns), sizeof(size_t));

  if (simulationInfo.rows == 0 || simulationInfo.columns == 0) {
    std::cerr << "Error: Invalid plate dimensions in file " << simulationInfo.path << std::endl;
    return EXIT_FAILURE;
  }

  simulationInfo.currentPlate.resize(simulationInfo.rows, std::vector<double>(simulationInfo.columns));
  simulationInfo.previousPlate.resize(simulationInfo.rows, std::vector<double>(simulationInfo.columns));

  for (size_t i = 0; i < simulationInfo.rows; ++i) {
    if (!file.read(reinterpret_cast<char*>(&simulationInfo.currentPlate[i][0]),
                   simulationInfo.columns * sizeof(double))) {
      std::cerr << "Error: Failed to read data from " << simulationInfo.path << std::endl;
      return EXIT_FAILURE;
    }
  }

  simulationInfo.previousPlate = simulationInfo.currentPlate;

  file.close();
  return EXIT_SUCCESS;
}

// Function to write the plate data to a binary file
int write_plate(SimulationInfo& simulationInfo) {
  std::string outputPath = simulationInfo.path.substr(0, simulationInfo.path.length() - 4) + 
                           "-" + std::to_string(simulationInfo.state) + ".bin";
  std::ofstream file(outputPath, std::ios::binary);

  if (!file) {
    std::cerr << "Error: Could not create file for plate " << outputPath << std::endl;
    return EXIT_FAILURE;
  }

  file.write(reinterpret_cast<const char*>(&simulationInfo.rows), sizeof(size_t));
  file.write(reinterpret_cast<const char*>(&simulationInfo.columns), sizeof(size_t));

  for (const auto& row : simulationInfo.currentPlate) {
    file.write(reinterpret_cast<const char*>(row.data()), row.size() * sizeof(double));
  }

  file.close();
  return EXIT_SUCCESS;
}

// Function to write the simulation report to file
int write_report_file(const std::vector<SimulationInfo>& simulationInfo) {
  std::string fullPath = simulationInfo[0].directory + "/output.txt";
  std::ofstream reportFile(fullPath, std::ios::trunc);

  if (!reportFile) {
    std::cerr << "Error opening output file: " << fullPath << std::endl;
    return EXIT_FAILURE;
  }

  for (const auto& info : simulationInfo) {
    double totalTime = info.state * info.time;

    reportFile << info.binary << "\t"
               << info.time << "\t"
               << info.thermalDiffusivity << "\t"
               << info.dimensions << "\t"
               << info.epsilon << "\t"
               << info.state << "\t"
               << format_time(static_cast<time_t>(totalTime)) << std::endl;
  }

  reportFile.close();
  std::cout << "Output generated in folder: " << simulationInfo[0].directory << std::endl;

  return EXIT_SUCCESS;
}

// Function to prepare and initialize the simulation
int prepare_simulation(SimulationInfo& simulationInfo) {
  if (read_plate(simulationInfo) != EXIT_SUCCESS) {
    std::cerr << "Error reading binary file: " << simulationInfo.path << std::endl;
    return EXIT_FAILURE;
  }

  simulationInfo.state = start_simulation(simulationInfo);

  if (write_plate(simulationInfo) != EXIT_SUCCESS) {
    std::cerr << "Error writing binary file: " << simulationInfo.path << std::endl;
    return EXIT_FAILURE;
  }
  
  return EXIT_SUCCESS;
}

int64_t start_simulation(SimulationInfo& simulationInfo) {
  int64_t max_iterations = 1000000;  // Define un límite máximo para las iteraciones
  int64_t iteration_count = 0;
  const double factor = simulationInfo.time * simulationInfo.thermalDiffusivity / 
                        (simulationInfo.dimensions * simulationInfo.dimensions);
  
  while (iteration_count < max_iterations) {
    iteration_count++;
    simulationInfo.state++;
    for (size_t row = 1; row < simulationInfo.rows - 1; row++) {
      for (size_t col = 1; col < simulationInfo.columns - 1; col++) {
        calculate_temperature(row, col, simulationInfo, factor);
      }
    }
    if (is_temperature_equilibrated(simulationInfo)) {
      return simulationInfo.state;
    }
    copy_future_to_previous(simulationInfo);
  }
  return simulationInfo.state;
}

void calculate_temperature(size_t row, size_t col, SimulationInfo& simulationInfo, double factor) {
  double sum_neighbors = simulationInfo.previousPlate[row-1][col] +
                         simulationInfo.previousPlate[row+1][col] +
                         simulationInfo.previousPlate[row][col-1] +
                         simulationInfo.previousPlate[row][col+1];
  double lost_energy = 4 * simulationInfo.previousPlate[row][col];
  simulationInfo.currentPlate[row][col] = simulationInfo.previousPlate[row][col] + 
                                          factor * (sum_neighbors - lost_energy);
}

bool is_temperature_equilibrated(const SimulationInfo& simulationInfo) {
  for (size_t row = 1; row < simulationInfo.rows - 1; ++row) {
    for (size_t col = 1; col < simulationInfo.columns - 1; ++col) {
      if (std::abs(simulationInfo.currentPlate[row][col] - 
                   simulationInfo.previousPlate[row][col]) > simulationInfo.epsilon) {
        return false;
      }
    }
  }
  return true;
}

void copy_future_to_previous(SimulationInfo& simulationInfo) {
  for (size_t row = 0; row < simulationInfo.rows; ++row) {
    for (size_t col = 0; col < simulationInfo.columns; ++col) {
      simulationInfo.previousPlate[row][col] = simulationInfo.currentPlate[row][col];
    }
  }
}
