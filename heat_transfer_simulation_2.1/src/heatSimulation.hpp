#ifndef HEAT_SIMULATION_HPP
#define HEAT_SIMULATION_HPP

#include <string>
#include <vector>

// Struct to hold simulation information
struct SimulationInfo {
  std::string path;
  std::string directory;
  std::string binary;
  double time;
  double thermalDiffusivity;
  double dimensions;
  double epsilon;
  int state;
  size_t rows;
  size_t columns;
  std::vector<std::vector<double>> currentPlate;
  std::vector<std::vector<double>> previousPlate;
};

// Function to format time
std::string format_time(const time_t seconds);

// Function to read the work file
int read_work_file(const std::string& filePath, std::vector<SimulationInfo>& simulationInfo);

// Function to parse a line of the text file
bool parse_line(SimulationInfo& simulationInfo, const std::string& line);

// Function to read the plate data from a binary file
int read_plate(SimulationInfo& simulationInfo);

#endif // HEAT_SIMULATION_HPP

// TODO(you) preparar la simulacion
// TODO(you) iniciar la simulacion
// TODO(you) tempratura equilibrada