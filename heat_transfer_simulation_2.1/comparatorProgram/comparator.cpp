#include "comparator.hpp"
#include <iostream>
#include <fstream>
#include <cmath>

void print_usage(const char* program_name) {
    std::cerr << "Usage: " << program_name << " <file1> <file2> <epsilon>"
     << std::endl;
}

bool read_plate(const std::string& path, size_t& rows, size_t& columns
    , std::vector<std::vector<double>>& plate) {
    std::ifstream file(path, std::ios::binary);
    if (!file) {
        std::cerr << "Error opening file: " << path << std::endl;
        return false;
    }

    file.read(reinterpret_cast<char*>(&rows), sizeof(rows));
    file.read(reinterpret_cast<char*>(&columns), sizeof(columns));

    plate.resize(rows, std::vector<double>(columns));
    for (size_t i = 0; i < rows; ++i) {
        file.read(reinterpret_cast<char*>(plate[i].data())
            , columns * sizeof(double));
    }

    file.close();
    return true;
}

int compare_files(const std::string& file1Path, const std::string& file2Path
    , double epsilon) {
    size_t rows1, columns1, rows2, columns2;
    std::vector<std::vector<double>> plate1, plate2;

    if (!read_plate(file1Path, rows1, columns1, plate1) ||
        !read_plate(file2Path, rows2, columns2, plate2)) {
        return EXIT_FAILURE;
    }

    if (rows1 != rows2 || columns1 != columns2) {
        std::cerr << "Files have different dimensions." << std::endl;
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < rows1; ++i) {
        for (size_t j = 0; j < columns1; ++j) {
            if (std::fabs(plate1[i][j] - plate2[i][j]) > epsilon) {
                std::cerr << "Files differ at cell (" << i << ", " << j
                << "): " << plate1[i][j] << " vs " << plate2[i][j] << std::endl;
                return EXIT_FAILURE;
            }
        }
    }

    std::cout << "Files are identical within the given epsilon." << std::endl;
    return EXIT_SUCCESS;
}
