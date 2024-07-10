// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo,
// Isabella Rodriguez>

#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include <cstring>
#include <ctime>
#include <utility>

#include "heatSimulation.hpp"

std::string format_time(const time_t seconds) {
  char text[48];  // YYYY/MM/DD hh:mm:ss
  // Convertir a tiempo GMT
  const std::tm& gmt = *std::gmtime(&seconds);
  snprintf(text, sizeof(text), "%04d/%02d/%02d\t%02d:%02d:%02d",
    gmt.tm_year - 70, gmt.tm_mon, gmt.tm_mday - 1, gmt.tm_hour, gmt.tm_min,
    gmt.tm_sec);
  return text;
}

int write_report_file(std::vector<SimulationInfo_t>& simulationInfo) {
  // Construir la ruta completa del archivo de salida
  std::string fullPath = simulationInfo[0].directory + "/output.txt";
  std::ofstream reportFile(fullPath, std::ios::trunc);
  // Verificar si el archivo se abrió correctamente
  if (!reportFile) {
    std::cerr << "Error opening output file: " << fullPath << std::endl;
    return EXIT_FAILURE;
  }
  // Escribir la información de las simulaciones en el archivo
  for (const auto& info : simulationInfo) {
    double totalTime = info.state * info.time;
    reportFile << info.binary << "\t";
    reportFile << info.time << "\t";
    reportFile << info.thermalDiffusivity << "\t";
    reportFile << info.dimensions << "\t";
    reportFile << info.epsilon << "\t";
    reportFile << info.state << "\t";
    reportFile << format_time(static_cast<time_t>(totalTime)) << std::endl;
  }
  // Cerrar el archivo
  reportFile.close();
  std::cout << "Output generated in folder: " << simulationInfo[0].directory <<
    std::endl;

  return EXIT_SUCCESS;
}

int read_work_file(std::string filePath, std::vector<SimulationInfo_t>&
  simulationInfo) {
  std::ifstream inputFile(filePath);
  // Verificar si el archivo se abrió correctamente
  if (!inputFile) {
    std::cerr << "Error opening input file: " << filePath << std::endl;
    return EXIT_FAILURE;
  }
  // Encontrar la posición del último "/"
  size_t lastSlashPos = filePath.rfind("/");
  std::string line;
  while (std::getline(inputFile, line)) {
    SimulationInfo_t info;
    // Establecer el directorio de trabajo
    info.directory = filePath.substr(0, lastSlashPos + 1);
    // Parsear la línea y verificar si es válida
    if (parse_line(info, line)) {
      // Agregar la información de la simulación al vector
      simulationInfo.emplace_back(info);
    }
  }

  return EXIT_SUCCESS;
}

bool parse_line(SimulationInfo_t& simulationInfo, const std::string& line) {
  // Convertir la línea en un stream para lectura
  std::istringstream ss(line);
  // Vector para almacenar los campos
  std::vector<std::string> fields;
  std::string field;
  // Leer todos los campos de la línea
  while (ss >> field) {
    fields.push_back(field);
  }
  // Verificar si el número de campos es correcto
  if (fields.size() != 5) {
    std::cerr << "Error: Line does not have 5 fields." << std::endl;
    return false;
  }
  // Asignar los valores a los campos de `simulationInfo`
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
  // Sumar las temperaturas de los vecinos
  double sum_neighbors = simulationInfo.previousPlate[row-1][col] +
                         simulationInfo.previousPlate[row+1][col] +
                         simulationInfo.previousPlate[row][col-1] +
                         simulationInfo.previousPlate[row][col+1];
  // Calcular la energía perdida
  double lost_energy = 4 * simulationInfo.previousPlate[row][col];
  // Calcular el factor basado en el tiempo y la difusividad térmica
  double factor = simulationInfo.time * simulationInfo.thermalDiffusivity /
                  (simulationInfo.dimensions * simulationInfo.dimensions);
  // Actualizar la temperatura de la celda actual
  simulationInfo.currentPlate[row][col] =
    simulationInfo.previousPlate[row][col] + factor * (sum_neighbors -
      lost_energy);
}

int read_plate(SimulationInfo_t& simulationInfo) {
  std::ifstream file(simulationInfo.path, std::ios::binary);
  // Verificar si el archivo se abrió correctamente
  if (!file) {
    std::cerr << "Error: Could not read plate " << simulationInfo.path <<
      std::endl;
    return EXIT_FAILURE;
  }
  // Leer el número de filas y columnas
  file.read(reinterpret_cast<char*>(&simulationInfo.rows), sizeof(size_t));
  file.read(reinterpret_cast<char*>(&simulationInfo.columns), sizeof(size_t));
  // Redimensionar las matrices de placas
  simulationInfo.currentPlate.resize(simulationInfo.rows,
    std::vector<double>(simulationInfo.columns));
  simulationInfo.previousPlate.resize(simulationInfo.rows,
    std::vector<double>(simulationInfo.columns));
  // Leer los datos de la placa actual y copiarlos a la placa anterior
  for (size_t i = 0; i < simulationInfo.rows; ++i) {
    file.read(reinterpret_cast<char*>(simulationInfo.currentPlate[i].data()),
      simulationInfo.columns * sizeof(double));
    simulationInfo.previousPlate[i] = simulationInfo.currentPlate[i];
  }
  // Cerrar el archivo
  file.close();
  return EXIT_SUCCESS;
}

int write_plate(SimulationInfo_t& simulationInfo) {
  // Construir la ruta del archivo de salida
  std::string path = simulationInfo.path.substr(0,
    simulationInfo.path.length() - 4) + "-" +
      std::to_string(simulationInfo.state) + ".bin";
  std::ofstream file(path, std::ios::binary);
  // Verificar si el archivo se abrió correctamente
  if (!file) {
    std::cerr << "Error: Could not create file for plate " << path << std::endl;
    return EXIT_FAILURE;
  }
  // Escribir el número de filas y columnas
  file.write(reinterpret_cast<char*>(&simulationInfo.rows), sizeof(size_t));
  file.write(reinterpret_cast<char*>(&simulationInfo.columns), sizeof(size_t));
  // Escribir los datos de la placa actual
  for (const auto& row : simulationInfo.currentPlate) {
    file.write(reinterpret_cast<const char*>(row.data()),
      row.size() * sizeof(double));
  }
  // Cerrar el archivo
  file.close();
  return EXIT_SUCCESS;
}

int prepare_simulation(SimulationInfo_t& simulationInfo) {
  // Leer la placa desde el archivo binario
  if (read_plate(simulationInfo) != EXIT_SUCCESS) {
    std::cerr << "Error reading binary file: " <<
      simulationInfo.path << std::endl;
    return EXIT_FAILURE;
  }
  // Iniciar la simulación y actualizar el estado de la simulación
  simulationInfo.state = start_simulation(simulationInfo);
  // Escribir la placa actualizada al archivo binario
  if (write_plate(simulationInfo) != EXIT_SUCCESS) {
    std::cerr << "Error writing binary file: " <<
      simulationInfo.path << std::endl;
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}

int64_t start_simulation(SimulationInfo_t& simulationInfo) {
  while (true) {
    // Incrementar el estado de la simulación
    simulationInfo.state++;
    for (size_t row = 1; row < simulationInfo.rows - 1; row++) {
      for (size_t col = 1; col < simulationInfo.columns - 1; col++) {
        calculate_temperature(row, col, simulationInfo);
      }
    }
    // Verificar si la temperatura se ha equilibrado
    if (is_temperature_equilibrated(simulationInfo)) {
      return simulationInfo.state;
    }
    // Intercambiar las placas actual y anterior para la siguiente iteración
    std::swap(simulationInfo.previousPlate, simulationInfo.currentPlate);
  }
  return simulationInfo.state;
}

bool is_temperature_equilibrated(SimulationInfo_t& simulationInfo) {
  // Comprobar si la diferencia de temperatura entre la placa actual
  // y la anterior es menor que epsilon
  for (size_t row = 1; row < simulationInfo.rows - 1; ++row) {
    for (size_t col = 1; col < simulationInfo.columns - 1; ++col) {
      if (std::abs(simulationInfo.currentPlate[row][col] -
        simulationInfo.previousPlate[row][col]) > simulationInfo.epsilon) {
        return false;  // La temperatura no está equilibrada
      }
    }
  }
  return true;  // La temperatura está equilibrada
}

// Add serialize and deserialize functions
std::vector<char> serialize_simulation_info(const
  std::vector<SimulationInfo_t>& simulationInfo) {
  // Buffer para almacenar los datos serializados
  std::vector<char> buffer;
  for (const auto& info : simulationInfo) {
    // Serializar el tamaño y contenido del campo `path`
    size_t path_length = info.path.size();
    buffer.insert(buffer.end(), reinterpret_cast<const char*>(&path_length),
      reinterpret_cast<const char*>(&path_length) + sizeof(path_length));
    buffer.insert(buffer.end(), info.path.begin(), info.path.end());
    // Serializar el tamaño y contenido del campo `directory`
    size_t directory_length = info.directory.size();
    buffer.insert(buffer.end(),
      reinterpret_cast<const char*>(&directory_length),
        reinterpret_cast<const char*>(&directory_length) +
        sizeof(directory_length));
    buffer.insert(buffer.end(), info.directory.begin(), info.directory.end());
    // Serializar el tamaño y contenido del campo `binary`
    size_t binary_length = info.binary.size();
    buffer.insert(buffer.end(), reinterpret_cast<const char*>(&binary_length),
      reinterpret_cast<const char*>(&binary_length) + sizeof(binary_length));
    buffer.insert(buffer.end(), info.binary.begin(), info.binary.end());
    // Serializar los campos numéricos
    buffer.insert(buffer.end(),
    reinterpret_cast<const char*>(&info.thermalDiffusivity),
      reinterpret_cast<const char*>(&info.thermalDiffusivity) +
      sizeof(info.thermalDiffusivity));
    buffer.insert(buffer.end(), reinterpret_cast<const char*>(&info.rows),
      reinterpret_cast<const char*>(&info.rows) + sizeof(info.rows));
    buffer.insert(buffer.end(), reinterpret_cast<const char*>(&info.columns),
      reinterpret_cast<const char*>(&info.columns) + sizeof(info.columns));
    buffer.insert(buffer.end(), reinterpret_cast<const char*>(&info.dimensions),
      reinterpret_cast<const char*>(&info.dimensions) +
        sizeof(info.dimensions));
    buffer.insert(buffer.end(), reinterpret_cast<const char*>(&info.time),
      reinterpret_cast<const char*>(&info.time) + sizeof(info.time));
    buffer.insert(buffer.end(), reinterpret_cast<const char*>(&info.epsilon),
      reinterpret_cast<const char*>(&info.epsilon) + sizeof(info.epsilon));
    buffer.insert(buffer.end(), reinterpret_cast<const char*>(&info.state),
      reinterpret_cast<const char*>(&info.state) + sizeof(info.state));
  }
  return buffer;
}

std::vector<SimulationInfo_t> deserialize_simulation_info(const
  std::vector<char>& buffer) {
  std::vector<SimulationInfo_t> simulationInfo;
  // Desplazamiento actual en el buffer
  size_t offset = 0;
  while (offset < buffer.size()) {
    SimulationInfo_t info;
    // Deserializar el tamaño y contenido del campo `path`
    size_t path_length;
    std::memcpy(&path_length, &buffer[offset], sizeof(path_length));
    offset += sizeof(path_length);
    info.path = std::string(&buffer[offset], path_length);
    offset += path_length;
    // Deserializar el tamaño y contenido del campo `directory`
    size_t directory_length;
    std::memcpy(&directory_length, &buffer[offset], sizeof(directory_length));
    offset += sizeof(directory_length);
    info.directory = std::string(&buffer[offset], directory_length);
    offset += directory_length;
    // Deserializar el tamaño y contenido del campo `binary`
    size_t binary_length;
    std::memcpy(&binary_length, &buffer[offset], sizeof(binary_length));
    offset += sizeof(binary_length);
    info.binary = std::string(&buffer[offset], binary_length);
    offset += binary_length;
    // Deserializar los campos numéricos
    std::memcpy(&info.thermalDiffusivity, &buffer[offset],
      sizeof(info.thermalDiffusivity));
    offset += sizeof(info.thermalDiffusivity);
    std::memcpy(&info.rows, &buffer[offset], sizeof(info.rows));
    offset += sizeof(info.rows);
    std::memcpy(&info.columns, &buffer[offset], sizeof(info.columns));
    offset += sizeof(info.columns);
    std::memcpy(&info.dimensions, &buffer[offset], sizeof(info.dimensions));
    offset += sizeof(info.dimensions);
    std::memcpy(&info.time, &buffer[offset], sizeof(info.time));
    offset += sizeof(info.time);
    std::memcpy(&info.epsilon, &buffer[offset], sizeof(info.epsilon));
    offset += sizeof(info.epsilon);
    std::memcpy(&info.state, &buffer[offset], sizeof(info.state));
    offset += sizeof(info.state);

    simulationInfo.push_back(info);
  }
  // Devolver el vector con los datos deserializados
  return simulationInfo;
}
