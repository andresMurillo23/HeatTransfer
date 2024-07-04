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
  int state = 0;
  size_t rows = 0;
  size_t columns = 0;
  std::vector<std::vector<double>> currentPlate;
  std::vector<std::vector<double>> previousPlate;
};

// Function to format time
std::string format_time(const time_t seconds);

// Function to write the simulation report to file
int write_report_file(const std::vector<SimulationInfo>& simulationInfo);

// Function to read the work file
int read_work_file(const std::string& filePath, std::vector<SimulationInfo>& simulationInfo);

// Function to parse a line of the text file
bool parse_line(SimulationInfo& simulationInfo, const std::string& line);

// Function to read the plate data from a binary file
int read_plate(SimulationInfo& simulationInfo);

// Function to write the plate data to a binary file
int write_plate(SimulationInfo& simulationInfo);

// Function to initialize and prepare the simulation
int prepare_simulation(SimulationInfo& simulationInfo);

// Function to start the heat simulation
int64_t start_simulation(SimulationInfo& simulationInfo);

// Function to calculate the temperature of a cell
void calculate_temperature(size_t row, size_t col, SimulationInfo& simulationInfo, double factor);

// Function to check if the temperature has equilibrated
bool is_temperature_equilibrated(const SimulationInfo& simulationInfo);

// Function to copy future plate to previous plate
void copy_future_to_previous(SimulationInfo& simulationInfo);

#endif // HEAT_SIMULATION_HPP
