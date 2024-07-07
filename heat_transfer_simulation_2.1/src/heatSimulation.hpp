// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, 
// Isabella Rodriguez>
#ifndef HEATSIMULATION_HPP
#define HEATSIMULATION_HPP

#include <inttypes.h>
#include <string>
#include <vector>

/**
 * @brief Estructura para almacenar información de simulación.
 */
typedef struct SimulationInfo {
  std::string path; /**< Ruta del archivo de simulación. */
  std::string directory; /**< Directorio que contiene el archivo de simulación.*/
  std::string binary; /**< Nombre del archivo binario. */
  double thermalDiffusivity = 0; /**< Coeficiente de difusividad térmica. */
  size_t rows = 0; /**< Número de filas en la placa. */
  size_t columns = 0; /**< Número de columnas en la placa. */
  double dimensions = 0; /**< Dimensiones de la placa. */
  double time = 0; /**< Paso de tiempo para la simulación. */
  double epsilon = 0; /**< Valor epsilon para la verificación de equilibrio. */
  size_t state = 0; /**< Estado actual de la simulación. */
  std::vector<std::vector<double>> previousPlate; /**< Estado previo de la placa.*/
  std::vector<std::vector<double>> currentPlate; /**< Estado actual de la placa. */
} SimulationInfo_t;

/**
 * @brief Lee la información de simulación desde un archivo.
 * 
 * @param filePath Ruta al archivo de trabajo que contiene los datos de 
 * simulación.
 * @param simulationInfo Vector para almacenar la información de simulación 
 * parseada.
 * @return int EXIT_SUCCESS si se lee correctamente, EXIT_FAILURE en 
 * caso contrario.
 */
int read_work_file(const std::string filePath
  , std::vector<SimulationInfo_t>& simulationInfo);

/**
 * @brief Parsea una línea de datos de simulación.
 * 
 * @param simulationInfo Estructura SimulationInfo_t para almacenar 
 * los datos parseados.
 * @param line Línea de texto que contiene parámetros de simulación.
 * @return bool True si el parseo es exitoso, false en caso contrario.
 */
bool parse_line(SimulationInfo_t& simulationInfo, const std::string& line);

/**
 * @brief Lee las dimensiones y datos de la placa desde un archivo binario.
 * 
 * @param simulationInfo Estructura SimulationInfo_t para almacenar los
 *  datos de la placa.
 * @return int EXIT_SUCCESS si se lee correctamente, EXIT_FAILURE en
 * caso contrario.
 */
int read_plate(SimulationInfo_t& simulationInfo);

/**
 * @brief Prepara la simulación inicializando los datos de la placa.
 * 
 * @param simulationInfo Estructura SimulationInfo_t que contiene
 * los datos de simulación.
 * @return int EXIT_SUCCESS si la preparación es exitosa,
 * EXIT_FAILURE en caso contrario.
 */
int prepare_simulation(SimulationInfo_t& simulationInfo);

/**
 * @brief Inicia el proceso de simulación.
 * 
 * @param simulationInfo Estructura SimulationInfo_t que
 * contiene los datos de simulación.
 * @return int64_t Estado final del proceso de simulación.
 */
int64_t start_simulation(SimulationInfo_t& simulationInfo);

/**
 * @brief Calcula la temperatura en una celda específica de la placa.
 * 
 * @param row Índice de fila de la celda.
 * @param col Índice de columna de la celda.
 * @param simulationInfo Estructura SimulationInfo_t que contiene
 * los datos de simulación.
 */
void calculate_temperature(size_t row, size_t col
  , SimulationInfo_t& simulationInfo);

/**
 * @brief Verifica si la temperatura en la placa se ha equilibrado.
 * 
 * @param simulationInfo Estructura SimulationInfo_t que contiene
 * los datos de simulación.
 * @return bool True si la temperatura se ha equilibrado, false en 
 * caso contrario.
 */
bool is_temperature_equilibrated(SimulationInfo_t& simulationInfo);

/**
 * @brief Escribe las dimensiones y datos de la placa a un archivo binario.
 * 
 * @param simulationInfo Estructura SimulationInfo_t que contiene 
 * los datos de la placa.
 * @return int EXIT_SUCCESS si la escritura es exitosa, EXIT_FAILURE
 * en caso contrario.
 */
int write_plate(SimulationInfo_t& simulationInfo);

/**
 * @brief Formatea el tiempo en segundos a una cadena de texto.
 * 
 * @param seconds Tiempo en segundos para formatear.
 * @return std::string Cadena de texto formateada en
 * formato "YYYY/MM/DD hh:mm:ss".
 */
std::string format_time(const time_t seconds);

/**
 * @brief Escribe el informe de simulación a un archivo.
 * 
 * @param simulationInfo Vector que contiene la información de simulación.
 * @return int EXIT_SUCCESS si la escritura es exitosa, EXIT_FAILURE en
 * caso contrario.
 */
int write_report_file(std::vector<SimulationInfo_t>& simulationInfo);

#endif
