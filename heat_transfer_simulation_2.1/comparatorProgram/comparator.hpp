#ifndef COMPARATOR_HPP
#define COMPARATOR_HPP

#include <string>
#include <vector>

void print_usage(const char* program_name);

bool read_plate(const std::string& path, size_t& rows, size_t& columns, std::vector<std::vector<double>>& plate);

int compare_files(const std::string& file1Path, const std::string& file2Path, double epsilon);

#endif // COMPARATOR_HPP
