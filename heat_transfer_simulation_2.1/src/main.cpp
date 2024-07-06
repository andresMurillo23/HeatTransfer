#include <iostream>
#include <vector>
#include <chrono>
#include "heatSimulation.hpp"

void print_usage(const char* program_name) {
  std::cerr << "Usage: " << program_name << " <path_to_job_file>" << std::endl;
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    print_usage(argv[0]);
    return EXIT_FAILURE;
  }

  std::vector<SimulationInfo_t> simulationInfo;
  std::string workFilePath = argv[1];

  std::cout << "Opening file: " << workFilePath << std::endl;

  if (read_work_file(workFilePath, simulationInfo) == EXIT_FAILURE) {
    std::cerr << "Failed to read work file: " << workFilePath << std::endl;
    return EXIT_FAILURE;
  }

  auto start_time = std::chrono::high_resolution_clock::now();

  bool all_simulations_success = true;

  for (auto& info : simulationInfo) {
    std::cout << "Preparing simulation for: " << info.binary << std::endl;
    if (prepare_simulation(info) != EXIT_SUCCESS) {
      std::cerr << "Failed to prepare simulation for: " << info.binary << std::endl;
      all_simulations_success = false;
    }
  }

  if (write_report_file(simulationInfo) == EXIT_FAILURE) {
    std::cerr << "Failed to write simulation report" << std::endl;
    return EXIT_FAILURE;
  }

  auto end_time = std::chrono::high_resolution_clock::now();
  std::chrono::duration<double> duration = end_time - start_time;
  std::cout << "Total execution time: " << duration.count() << " seconds." << std::endl;

  if (all_simulations_success) {
    std::cout << "All simulations completed successfully." << std::endl;
  } else {
    std::cerr << "Some simulations failed. Check the logs for more details." << std::endl;
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
// #include <iostream>
// #include <vector>
// #include <omp.h>
// #include <sstream>
// #include <chrono>
// #include "heatSimulation.hpp"

// void print_usage(const char* program_name) {
//   std::cerr << "Usage: " << program_name << " <path_to_job_file> [<num_threads>]" << std::endl;
// }

// int main(int argc, char *argv[]) {
//   if (argc != 2 && argc != 3) {
//     print_usage(argv[0]);
//     return EXIT_FAILURE;
//   }

//   std::vector<SimulationInfo_t> simulationInfo;
//   std::string workFilePath = argv[1];
//   size_t numThreads;

//   if (argc == 3) {
//     numThreads = strtoll(argv[2], nullptr, 10);
//   } else {
//     numThreads = omp_get_max_threads();
//   }

//   std::cout << "Opening file: " << workFilePath << std::endl;

//   if (read_work_file(workFilePath, simulationInfo) == EXIT_FAILURE) {
//     std::cerr << "Failed to read work file: " << workFilePath << std::endl;
//     return EXIT_FAILURE;
//   }

//   auto start_time = std::chrono::high_resolution_clock::now();

//   bool all_simulations_success = true;
//   std::vector<std::string> output_messages(simulationInfo.size());
//   std::vector<std::string> error_messages(simulationInfo.size());

//   #pragma omp parallel for schedule(dynamic) num_threads(numThreads) \
//     default(none) shared(simulationInfo, all_simulations_success, output_messages, error_messages)
//   for (size_t i = 0; i < simulationInfo.size(); ++i) {
//     std::stringstream ss;
//     ss << "Preparing simulation for: " << simulationInfo[i].binary << std::endl;
//     output_messages[i] = ss.str();

//     if (prepare_simulation(simulationInfo[i]) != EXIT_SUCCESS) {
//       std::stringstream ss_err;
//       ss_err << "Failed to prepare simulation for: " << simulationInfo[i].binary << std::endl;
//       error_messages[i] = ss_err.str();
//       all_simulations_success = false;
//     }
//   }

//   // Print collected messages outside the parallel region
//   for (const auto& message : output_messages) {
//     std::cout << message;
//   }
//   for (const auto& error_message : error_messages) {
//     if (!error_message.empty()) {
//       std::cerr << error_message;
//     }
//   }

//   if (write_report_file(simulationInfo) == EXIT_FAILURE) {
//     std::cerr << "Failed to write simulation report" << std::endl;
//     return EXIT_FAILURE;
//   }

//   auto end_time = std::chrono::high_resolution_clock::now();
//   std::chrono::duration<double> duration = end_time - start_time;
//   std::cout << "Total execution time: " << duration.count() << " seconds." << std::endl;

//   if (all_simulations_success) {
//     std::cout << "All simulations completed successfully." << std::endl;
//   } else {
//     std::cerr << "Some simulations failed. Check the logs for more details." << std::endl;
//     return EXIT_FAILURE;
//   }

//   return EXIT_SUCCESS;
// }
