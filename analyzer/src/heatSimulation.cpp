// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo,
// Isabella Rodriguez>

#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <vector>
#include <utility>
#include <string>
#include <ctime>

#include "heatSimulation.hpp"

std::string format_time(const time_t seconds) {
  char text[48];  // YYYY/MM/DD hh:mm:ss
  // initialize gmt with the GMT time of second
  const std::tm& gmt = *std::gmtime(&seconds);
  snprintf(text, sizeof(text), "%04d/%02d/%02d\t%02d:%02d:%02d",
    gmt.tm_year - 70, gmt.tm_mon, gmt.tm_mday - 1, gmt.tm_hour, gmt.tm_min,
    gmt.tm_sec);
  return text;
}

int write_report_file(std::vector<SimulationInfo_t>& simulationInfo) {
  // open output file "output.txt"
  std::string fullPath = simulationInfo[0].directory + "/output.txt";
  std::ofstream reportFile(fullPath, std::ios::trunc);

  if (!reportFile) {
    std::cerr << "Error opening output file: " << fullPath << std::endl;
    return EXIT_FAILURE;
  }
  // for each info in simulationInfo do
  for (const auto& info : simulationInfo) {
    // calculate totalTime
    double totalTime = info.state * info.time;
    // write info to output file
    reportFile << info.binary << "\t";
    reportFile << info.time << "\t";
    reportFile << info.thermalDiffusivity << "\t";
    reportFile << info.dimensions << "\t";
    reportFile << info.epsilon << "\t";
    reportFile << info.state << "\t";
    reportFile << format_time(static_cast<time_t>(totalTime)) << std::endl;
  }

  reportFile.close();
  std::cout << "Output generated in folder: " << simulationInfo[0].directory <<
    std::endl;

  return EXIT_SUCCESS;
}

int read_work_file(std::string filePath, std::vector<SimulationInfo_t>&
  simulationInfo) {
  // open input file filePath
  std::ifstream inputFile(filePath);
  // if fail to open do
  if (!inputFile) {
    std::cerr << "Error opening input file: " << filePath << std::endl;
    return EXIT_FAILURE;
  }

  size_t lastSlashPos = filePath.rfind("/");
  std::string line;
  while (std::getline(inputFile, line)) {
    // initialize info of SimulationInfo
    SimulationInfo_t info;
    info.directory = filePath.substr(0, lastSlashPos + 1);
    if (parse_line(info, line)) {
      // add info to simulationInfo
      simulationInfo.emplace_back(info);
    }
  }

  return EXIT_SUCCESS;
}

bool parse_line(SimulationInfo_t& simulationInfo, const std::string& line) {
  // initialize ss with line
  std::istringstream ss(line);
  // initialize fields as empty list
  std::vector<std::string> fields;
  std::string field;

  while (ss >> field) {
    // add field to fields
    fields.push_back(field);
  }

  if (fields.size() != 5) {
    std::cerr << "Error: Line does not have 5 fields." << std::endl;
    return false;
  }
  // set fields of simulationInfo using fields
  simulationInfo.path = simulationInfo.directory + fields[0];
  simulationInfo.binary = fields[0];
  simulationInfo.time = std::stod(fields[1]);
  simulationInfo.thermalDiffusivity = std::stod(fields[2]);
  simulationInfo.dimensions = std::stod(fields[3]);
  simulationInfo.epsilon = std::stod(fields[4]);

  return true;
}

void calculate_temperature(size_t row, size_t col, SimulationInfo_t&
  simulationInfo) {
  // calculate sum_neighbors
  double sum_neighbors = simulationInfo.previousPlate[row-1][col] +
                         simulationInfo.previousPlate[row+1][col] +
                         simulationInfo.previousPlate[row][col-1] +
                         simulationInfo.previousPlate[row][col+1];
  // calculate lost_energy
  double lost_energy = 4 * simulationInfo.previousPlate[row][col];
  // calculate factor
  double factor = simulationInfo.time * simulationInfo.thermalDiffusivity /
                  (simulationInfo.dimensions * simulationInfo.dimensions);
  // set simulationInfo.currentPlate
  simulationInfo.currentPlate[row][col] =
    simulationInfo.previousPlate[row][col] + factor * (sum_neighbors -
      lost_energy);
}

int read_plate(SimulationInfo_t& simulationInfo) {
  // open binary file simulationInfo.path
  std::ifstream file(simulationInfo.path, std::ios::binary);
  // if fail to open do
  if (!file) {
    std::cerr << "Error: Could not read plate " << simulationInfo.path <<
      std::endl;
    return EXIT_FAILURE;
  }
  // read rows and columns from file
  file.read(reinterpret_cast<char*>(&simulationInfo.rows), sizeof(size_t));
  file.read(reinterpret_cast<char*>(&simulationInfo.columns), sizeof(size_t));
  // resize currentPlate and previousPlate in simulationInfo
  simulationInfo.currentPlate.resize(simulationInfo.rows,
    std::vector<double>(simulationInfo.columns));
  simulationInfo.previousPlate.resize(simulationInfo.rows,
    std::vector<double>(simulationInfo.columns));

  for (size_t i = 0; i < simulationInfo.rows; ++i) {
    // read row of currentPlate from file
    file.read(reinterpret_cast<char*>(simulationInfo.currentPlate[i].data()),
      simulationInfo.columns * sizeof(double));
    // copy currentPlate[i] to previousPlate[i]
    simulationInfo.previousPlate[i] = simulationInfo.currentPlate[i];
  }

  file.close();
  return EXIT_SUCCESS;
}

int write_plate(SimulationInfo_t& simulationInfo) {
  // generate path using simulationInfo.path and simulationInfo.state
  std::string path = simulationInfo.path.substr(0,
    simulationInfo.path.length() - 4) + "-" +
      std::to_string(simulationInfo.state) + ".bin";
  std::ofstream file(path, std::ios::binary);
  // if fail to open do
  if (!file) {
    std::cerr << "Error: Could not create file for plate " << path << std::endl;
    return EXIT_FAILURE;
  }
  // write rows and columns to file
  file.write(reinterpret_cast<char*>(&simulationInfo.rows), sizeof(size_t));
  file.write(reinterpret_cast<char*>(&simulationInfo.columns), sizeof(size_t));
  //  for each row in currentPlate do
  for (const auto& row : simulationInfo.currentPlate) {
    // write row to file
    file.write(reinterpret_cast<const char*>(row.data()),
      row.size() * sizeof(double));
  }

  file.close();
  return EXIT_SUCCESS;
}

int prepare_simulation(SimulationInfo_t& simulationInfo) {
  // if read_plate(simulationInfo) is not EXIT_SUCCESS do
  if (read_plate(simulationInfo) != EXIT_SUCCESS) {
    std::cerr << "Error reading binary file: " <<
      simulationInfo.path << std::endl;
    return EXIT_FAILURE;
  }
  // set state using start_simulation(simulationInfo)
  simulationInfo.state = start_simulation(simulationInfo);
  // if write_plate(simulationInfo) is not EXIT_SUCCESS do
  if (write_plate(simulationInfo) != EXIT_SUCCESS) {
    std::cerr << "Error writing binary file: " <<
      simulationInfo.path << std::endl;
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}

int64_t start_simulation(SimulationInfo_t& simulationInfo) {
  while (true) {
    // increment simulationInfo.state
    simulationInfo.state++;
    for (size_t row = 1; row < simulationInfo.rows - 1; row++) {
      for (size_t col = 1; col < simulationInfo.columns - 1; col++) {
        // calculate_temperature(row, col, simulationInfo)
        calculate_temperature(row, col, simulationInfo);
      }
    }
    // if is_temperature_equilibrated(simulationInfo) is true do
    if (is_temperature_equilibrated(simulationInfo)) {
      return simulationInfo.state;
    }
    // swap previousPlate and currentPlate in simulationInfo
    std::swap(simulationInfo.previousPlate, simulationInfo.currentPlate);
  }
  return simulationInfo.state;
}

bool is_temperature_equilibrated(SimulationInfo_t& simulationInfo) {
  // for each row from 1 to rows - 1 do
  for (size_t row = 1; row < simulationInfo.rows - 1; ++row) {
    // for each col from 1 to columns - 1 do
    for (size_t col = 1; col < simulationInfo.columns - 1; ++col) {
      // if temperature difference is greater than epsilon do
      if (std::abs(simulationInfo.currentPlate[row][col] -
        simulationInfo.previousPlate[row][col]) > simulationInfo.epsilon) {
        return false;
      }
    }
  }
  return true;
}
