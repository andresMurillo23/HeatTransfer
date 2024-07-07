#ifndef HEATSIMULATION_HPP
#define HEATSIMULATION_HPP

#include <inttypes.h>
#include <string>
#include <vector>

typedef struct SimulationInfo {
  std::string path;
  std::string directory;
  std::string binary;
  double thermalDiffusivity = 0;
  size_t rows = 0;
  size_t columns = 0;
  double dimensions = 0;
  double time = 0;
  double epsilon = 0;
  size_t state = 0;
  std::vector<std::vector<double>> previousPlate;
  std::vector<std::vector<double>> currentPlate;
} SimulationInfo_t;

int read_work_file(const std::string filePath, std::vector<SimulationInfo_t>&
  simulationInfo);

bool parse_line(SimulationInfo_t& simulationInfo, const std::string& line);

int read_plate(SimulationInfo_t& simulationInfo);

int prepare_simulation(SimulationInfo_t& simulationInfo);

int64_t start_simulation(SimulationInfo_t& simulationInfo);

void calculate_temperature(size_t row, size_t col, SimulationInfo_t&
  simulationInfo);

bool is_temperature_equilibrated(SimulationInfo_t& simulationInfo);

int write_plate(SimulationInfo_t& simulationInfo);

std::string format_time(const time_t seconds);

int write_report_file(std::vector<SimulationInfo_t>& simulationInfo);

std::vector<char> serialize_simulation_info(const std::vector<SimulationInfo_t>& simulationInfo);

std::vector<SimulationInfo_t> deserialize_simulation_info(const std::vector<char>& buffer);
#endif
