# Avance serial: Simulación serial

En el contexto del problema de Transferencia de Calor, se ha desarrollado una implementación inicial que aborda la versión secuencial del problema, conforme se describe en el archivo principal de documentación del proyecto.

La sección 1.3.3 de la implementación aborda la mejora del rendimiento mediante la introducción de simulaciones concurrentes utilizando OpenMP (Open Multi-Processing). OpenMP facilita la programación paralela en sistemas de memoria compartida, permitiendo que múltiples hilos de ejecución trabajen simultáneamente en tareas específicas de la simulación.

La combinación de la versión secuencial y la implementación concurrente con OpenMP permite abordar eficazmente el problema de Transferencia de Calor, maximizando el uso de recursos computacionales disponibles y optimizando el tiempo de ejecución global del sistema.

Para mas informacion sobre la descripcion del problema:
[README principal](/README.md)

## Manual de usuario

### Construcción y Ejecución

Este programa está escrito en C, asegurando compatibilidad y rendimiento. Para compilarlo, necesitarás un compilador de C como GCC. Es posible compilar usando el makefile que esta dentro del directorio, pero tambien puede ser descargado en:

[MakeFile Profesor Jeisson](https://jeisson.ecci.ucr.ac.cr/misc/Makefile)

#### Para compilar simulacion con omp

Descripción de los Parámetros

1. Archivo de entrada

Abra la ruta del archivo desde la terminal, escriba los siguientes comandos:

```sh
make
```

En caso de querer correr el programa con cantidad de CPU disponibles en el equipo debe ser de la siguiente forma:

```sh
bin/heat_transfer_simulation_serial tests/job001/job001.txt
```

### Salida

```sh
Opening file: tests/job001/job001.txt
Preparing simulation for: plate001.bin
Preparing simulation for: plate001.bin
Preparing simulation for: plate001.bin
Preparing simulation for: plate001.bin
Preparing simulation for: plate002.bin
Preparing simulation for: plate002.bin
Output generated in folder: tests/job001/
All simulations completed successfully.
```

### Ejemplos de uso

Entrada esperada:

```sh
plate001.bin  1200  127  1000  2
plate001.bin  1200  127  1000  1.5
plate001.bin  1200  127  1000  1
plate001.bin  1200  127  1000  0.1
plate002.bin    60 0.08   450  0.075
plate002.bin    60 0.08   450  0.0000075
```

Salida esperada:

```sh
plate001.bin    1200    127 1000    2   2   0000/00/00 00:40:00
plate001.bin    1200    127 1000    1.5 3   0000/00/00 01:00:00
plate001.bin    1200    127 1000    1   4   0000/00/00 01:20:00
plate001.bin    1200    127 1000    0.1 11  0000/00/00 03:40:00
plate002.bin    60  0.08 450 0.075   1   0000/00/00 00:01:00
plate002.bin    60  0.08 450 7.5e-06 2904458 0005/06/09 23:38:00
```

## Programa de pruebas

Para ejecucion del programa de pruebas de la sección 1.3.2 se puede observar [README de programa de pruebas](/analyzer/readme.md)

### Referencias

‌[GeeksforGeeks. (2017, October 27). Basics of File Handling in C. GeeksforGeeks; GeeksforGeeks.](https://www.geeksforgeeks.org/basics-file-handling-c/)
