// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo, 
// Isabella Rodriguez>

#ifndef HEATSIMULATION_HPP
#define HEATSIMULATION_HPP

#include <inttypes.h>
#include <string>
#include <vector>

/**
 * @brief Estructura que contiene la información de simulación.
 */
typedef struct SimulationInfo {
  std::string path; ///< Ruta del archivo binario de la placa.
  std::string directory; ///< Directorio de trabajo para la simulación.
  std::string binary; ///< Nombre del archivo binario de la placa.
  double thermalDiffusivity = 0; ///< Difusividad térmica del material.
  size_t rows = 0; ///< Número de filas en la placa.
  size_t columns = 0; ///< Número de columnas en la placa.
  double dimensions = 0; ///< Dimensiones físicas de la placa.
  double time = 0; ///< Intervalo de tiempo para la simulación.
  double epsilon = 0; ///< Valor de epsilon para la equilibración térmica.
  size_t state = 0; ///< Estado actual de la simulación.
  ///< Placa anterior (estado previo).
  std::vector<std::vector<double>> previousPlate;
  ///< Placa actual (estado actual). 
  std::vector<std::vector<double>> currentPlate;
} SimulationInfo_t;

/**
 * @brief Lee el archivo de trabajo que contiene la configuración de la 
 * simulación.
 *
 * @param filePath Ruta del archivo de trabajo.
 * @param simulationInfo Vector donde se almacenará la información de 
 * simulación.
 * @return Entero que indica el resultado de la operación
 * (EXIT_SUCCESS o EXIT_FAILURE).
 */
int read_work_file(const std::string filePath
  , std::vector<SimulationInfo_t>& simulationInfo);

/**
 * @brief Parsea una línea del archivo de trabajo para extraer la
 * información de simulación.
 *
 * @param simulationInfo Referencia a la estructura donde se almacenará
 * la información parseada.
 * @param line Línea del archivo de trabajo que contiene los datos de
 * simulación.
 * @return Booleano que indica si el parsing fue exitoso (true) o no (false).
 */
bool parse_line(SimulationInfo_t& simulationInfo, const std::string& line);

/**
 * @brief Lee el archivo binario que contiene la placa de temperatura.
 *
 * @param simulationInfo Referencia a la estructura que contiene la
 *  información de la simulación.
 * @return Entero que indica el resultado de la operación
 * (EXIT_SUCCESS o EXIT_FAILURE).
 */
int read_plate(SimulationInfo_t& simulationInfo);

/**
 * @brief Prepara la simulación inicializando la placa desde el archivo binario.
 *
 * @param simulationInfo Referencia a la estructura que contiene la
 *  información de la simulación.
 * @return Entero que indica el resultado de la operación
 *  (EXIT_SUCCESS o EXIT_FAILURE).
 */
int prepare_simulation(SimulationInfo_t& simulationInfo);

/**
 * @brief Inicia la simulación del proceso de equilibrado de
 * temperatura en la placa.
 *
 * @param simulationInfo Referencia a la estructura que contiene la
 *  información de la simulación.
 * @return Entero de 64 bits que representa el estado final de la simulación.
 */
int64_t start_simulation(SimulationInfo_t& simulationInfo);

/**
 * @brief Calcula la temperatura en una posición específica de la placa.
 *
 * @param row Fila en la que se calcula la temperatura.
 * @param col Columna en la que se calcula la temperatura.
 * @param simulationInfo Referencia a la estructura que contiene la
 * información de la simulación.
 */
void calculate_temperature(size_t row, size_t col
  , SimulationInfo_t& simulationInfo);

/**
 * @brief Verifica si la placa ha alcanzado la equilibración térmica.
 *
 * @param simulationInfo Referencia a la estructura que contiene la
 * información de la simulación.
 * @return Booleano que indica si la placa ha alcanzado la equilibración
 * térmica (true) o no (false).
 */
bool is_temperature_equilibrated(SimulationInfo_t& simulationInfo);

/**
 * @brief Escribe la placa actual a un archivo binario.
 *
 * @param simulationInfo Referencia a la estructura que contiene la información
 * de la simulación.
 * @return Entero que indica el resultado de la operación
 * (EXIT_SUCCESS o EXIT_FAILURE).
 */
int write_plate(SimulationInfo_t& simulationInfo);

/**
 * @brief Formatea el tiempo en el formato YYYY/MM/DD hh:mm:ss.
 *
 * @param seconds Segundos desde la época Unix para formatear.
 * @return Cadena de texto con la fecha y hora formateada.
 */
std::string format_time(const time_t seconds);

/**
 * @brief Escribe un archivo de informe con los resultados de la simulación.
 *
 * @param simulationInfo Vector que contiene la información de todas las
 * simulaciones realizadas.
 * @return Entero que indica el resultado de la operación
 * (EXIT_SUCCESS o EXIT_FAILURE).
 */
int write_report_file(std::vector<SimulationInfo_t>& simulationInfo);

/**
 * @brief Serializa la información de simulación en un vector de caracteres.
 *
 * @param simulationInfo Vector que contiene la información de simulación
 * a serializar.
 * @return Vector de caracteres que representa la información serializada.
 */
std::vector<char> serialize_simulation_info
  (const std::vector<SimulationInfo_t>& simulationInfo);

/**
 * @brief Deserializa la información de simulación desde un 
 * vector de caracteres.
 *
 * @param buffer Vector de caracteres que contiene la información serializada.
 * @return Vector de estructuras SimulationInfo_t que representa la
 * información deserializada.
 */
std::vector<SimulationInfo_t> deserialize_simulation_info
  (const std::vector<char>& buffer);

#endif // HEATSIMULATION_HPP
