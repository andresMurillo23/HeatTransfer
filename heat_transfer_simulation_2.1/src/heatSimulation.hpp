#ifndef HEAT_SIMULATION_HPP
#define HEAT_SIMULATION_HPP

#include <string>
#include <vector>

// Struct to hold simulation information
struct SimulationInfo {
  std::string path;
  std::string directory;
  std::string binary;
  double time; //determinante t 
  double thermalDiffusivity; // constante a
  double dimensions; // h
  double epsilon; // epsilon
  int state; // k
  size_t rows; // i
  size_t columns; // j
  std::vector<std::vector<double>> currentPlate;
  std::vector<std::vector<double>> previousPlate;
};

// Function to format time
std::string format_time(const time_t seconds);

// Function to read the work file
int read_work_file(const std::string& filePath,
  std::vector<SimulationInfo>& simulationInfo);

// Function to parse a line of the text file
bool parse_line(SimulationInfo& simulationInfo, const std::string& line);

// Function to read the plate data from a binary file
int read_plate(SimulationInfo& simulationInfo);

// ecribri ren la placa 
int write_plate(SimulationInfo& SimulationInfo);

int prepare_simulation(SimulationInfo& SimulationInfo);

int64_t start_simulation(SimulationInfo& simulationInfo);

void calculate_temperature(size_t row, size_t col,
  SimulationInfo& simulationInfo);

bool is_temperature_equilibrated(const SimulationInfo& simulationInfo);

void copy_future_to_previous(SimulationInfo& simulationInfo);


// TODO(you) preparar la simulacion

// TODO(you) iniciar la simulacion
// TODO(you) tempratura equilibrada

#endif // HEAT_SIMULATION_HPP

