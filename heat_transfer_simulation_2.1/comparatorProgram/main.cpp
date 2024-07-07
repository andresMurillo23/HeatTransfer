// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo,
// Isabella Rodriguez>

#include <cstdlib>
#include "comparator.hpp"

int main(int argc, char *argv[]) {
  if (argc != 4) {
    print_usage(argv[0]);
    return EXIT_FAILURE;
  }

  std::string file1Path = argv[1];
  std::string file2Path = argv[2];
  double epsilon = std::stod(argv[3]);

  return compare_files(file1Path, file2Path, epsilon);
}
