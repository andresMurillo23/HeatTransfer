// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo,
// Isabella Rodriguez>

#include <cstdlib>
#include "analyzer.hpp"

int main(int argc, char *argv[]) {
  // Verifica que el número de argumentos sea correcto
  if (argc != 4) {
    print_usage(argv[0]);
    return EXIT_FAILURE;
  }
  // Obtiene las rutas de los archivos binarios de los argumentos
  std::string file1Path = argv[1];
  std::string file2Path = argv[2];
  // Obtiene el valor de epsilon del argumento
  double epsilon = std::stod(argv[3]);
  // llama el metodo de comparacion
  return compare_files(file1Path, file2Path, epsilon);
}
