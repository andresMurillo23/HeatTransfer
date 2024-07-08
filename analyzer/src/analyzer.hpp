// Copyright [2024] <Copyright Andres Murillo, Tatiana Paramo,
// Isabella Rodriguez>
#ifndef ANALYZER_HPP
#define ANALYZER_HPP

#include <string>
#include <vector>

/**
 * @brief Imprime el mensaje de uso del programa.
 * 
 * Esta función imprime el uso correcto del programa, incluyendo los argumentos
 * esperados en la línea de comandos.
 * 
 * @param program_name El nombre del ejecutable del programa.
 */
void print_usage(const char* program_name);

/**
 * @brief Lee una placa desde un archivo binario.
 * 
 * Esta función lee las dimensiones de la placa (filas y columnas) desde el
 * archivo binario especificado y luego lee los datos de la placa en el vector 2D proporcionado.
 * 
 * @param path La ruta al archivo binario que contiene los datos de la placa.
 * @param rows Referencia a una variable de tipo size_t para almacenar el número de filas en la placa.
 * @param columns Referencia a una variable de tipo size_t para almacenar el número de columnas en la placa.
 * @param plate Referencia a un vector 2D para almacenar los datos de la placa.
 * @return true si el archivo se leyó correctamente, false en caso contrario.
 */
bool read_plate(const std::string& path, size_t& rows, size_t& columns,
    std::vector<std::vector<double>>& plate);

/**
 * @brief Compara dos archivos de placas para verificar si son idénticos dentro de un epsilon dado.
 * 
 * Esta función lee dos archivos binarios que contienen datos de placas, compara sus dimensiones,
 * y luego compara los valores en cada celda. Si los valores difieren en más del epsilon dado,
 * la función informa la diferencia.
 * 
 * @param file1Path La ruta al primer archivo binario.
 * @param file2Path La ruta al segundo archivo binario.
 * @param epsilon El valor de tolerancia para comparar los datos de la placa.
 * @return int EXIT_SUCCESS si los archivos son idénticos dentro del epsilon dado, EXIT_FAILURE en caso contrario.
 */
int compare_files(const std::string& file1Path, const std::string& file2Path,
    double epsilon);

#endif  //  ANALYZER_HPP
