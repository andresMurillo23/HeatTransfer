// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo,
// Isabella Rodriguez>
#ifndef COMPARATOR_HPP
#define COMPARATOR_HPP

#include <string>
#include <vector>

/**
 * @brief Prints the usage message for the program.
 * 
 * This function prints the correct usage of the program, including the expected
 * command-line arguments.
 * 
 * @param program_name The name of the program executable.
 */
void print_usage(const char* program_name);

/**
 * @brief Reads a plate from a binary file.
 * 
 * This function reads the dimensions of the plate (rows and columns) from the
 * specified binary file and then reads the plate data into the provided 2D vector.
 * 
 * @param path The path to the binary file containing the plate data.
 * @param rows Reference to a size_t variable to store the number of rows in the plate.
 * @param columns Reference to a size_t variable to store the number of columns in the plate.
 * @param plate Reference to a 2D vector to store the plate data.
 * @return true if the file was read successfully, false otherwise.
 */
bool read_plate(const std::string& path, size_t& rows, size_t& columns,
    std::vector<std::vector<double>>& plate);

/**
 * @brief Compares two plate files to check if they are identical within a given epsilon.
 * 
 * This function reads two binary files containing plate data, compares their dimensions,
 * and then compares the values in each cell. If the values differ by more than the given
 * epsilon, the function reports the difference.
 * 
 * @param file1Path The path to the first binary file.
 * @param file2Path The path to the second binary file.
 * @param epsilon The tolerance value for comparing the plate data.
 * @return int EXIT_SUCCESS if the files are identical within the given epsilon, EXIT_FAILURE otherwise.
 */
int compare_files(const std::string& file1Path, const std::string& file2Path,
    double epsilon);

#endif  //  COMPARATOR_HPP
