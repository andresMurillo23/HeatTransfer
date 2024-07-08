// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo,
// Isabella Rodriguez>

#include <iostream>
#include <fstream>
#include <cmath>

#include "analyzer.hpp"
void print_usage(const char* program_name) {
  // Imprimir el mensaje de uso del programa con el nombre del programa
  // y los argumentos esperados
  std::cerr << "Usage: " << program_name << " <file1> <file2> <epsilon>"
    << std::endl;
}

bool read_plate(const std::string& path, size_t& rows, size_t& columns
  , std::vector<std::vector<double>>& plate) {
  std::ifstream file(path, std::ios::binary);
  if (!file) {
    // Mostrar un mensaje de error si no se puede abrir el archivo
    std::cerr << "Error opening file: " << path << std::endl;
    return false;
  }
  // Leer las dimensiones del plato (filas y columnas)
  file.read(reinterpret_cast<char*>(&rows), sizeof(rows));
  file.read(reinterpret_cast<char*>(&columns), sizeof(columns));
  // Redimensionar el vector `plate` para que se ajuste a las dimensiones leídas
  plate.resize(rows, std::vector<double>(columns));
  for (size_t i = 0; i < rows; ++i) {
    // Leer los datos del plato fila por fila
    file.read(reinterpret_cast<char*>(plate[i].data())
      , columns * sizeof(double));
  }
  // Cerrar el archivo
  file.close();
  return true;
}

int compare_files(const std::string& file1Path, const std::string& file2Path
  , double epsilon) {
  size_t rows1, columns1, rows2, columns2;
  std::vector<std::vector<double>> plate1, plate2;
  // Leer los datos del primer archivo
  if (!read_plate(file1Path, rows1, columns1, plate1) ||
      !read_plate(file2Path, rows2, columns2, plate2)) {
    return EXIT_FAILURE;
  }
  // Comprobar si los archivos tienen dimensiones diferentes
  if (rows1 != rows2 || columns1 != columns2) {
    std::cerr << "Files have different dimensions." << std::endl;
    return EXIT_FAILURE;
  }
  // Comparar los datos de los platos celda por celda
  for (size_t i = 0; i < rows1; ++i) {
    for (size_t j = 0; j < columns1; ++j) {
      if (std::fabs(plate1[i][j] - plate2[i][j]) > epsilon) {
        // Mostrar un mensaje de error si la diferencia entre las
        // celdas supera el epsilon
        std::cerr << "Files differ at cell (" << i << ", " << j
          << "): " << plate1[i][j] << " vs " << plate2[i][j] << std::endl;
        return EXIT_FAILURE;
      }
    }
  }
  // Mostrar un mensaje si los archivos son idénticos dentro del epsilon dado
  std::cout << "Files are identical within the given epsilon." << std::endl;
  return EXIT_SUCCESS;
}
