# Avance 2.2: Simulación MPI-OMP

La parte 2.2 del proyecto de transferencia de calor se enfoca en la implementación de una simulación paralela del modelo de transferencia de calor utilizando la interfaz de paso de mensajes (MPI). Esta sección requiere que los estudiantes distribuyan la carga de trabajo entre múltiples procesos para mejorar la eficiencia de la simulación. El objetivo es dividir el dominio de la simulación en subdominios más pequeños, asignar cada subdominio a un proceso diferente y coordinar la comunicación entre estos procesos para intercambiar información de las fronteras.

La implementación debe considerar la correcta partición del dominio, la comunicación eficiente entre procesos mediante el uso de MPI, y la correcta integración de los resultados para obtener una simulación coherente y precisa. Esto implica manejar aspectos como la sincronización de datos y el balance de carga para optimizar el rendimiento del programa paralelo.

## Manual de uso

### Construcción y Ejecución

Este programa está escrito en C, asegurando compatibilidad y rendimiento. Para compilarlo, necesitarás un compilador de C como GCC. Es posible compilar usando el makefile que esta dentro del directorio, pero tambien puede ser descargado en:

[MakeFile Profesor Jeisson](https://jeisson.ecci.ucr.ac.cr/misc/Makefile)

Para realizar la compilacion de ```mpi``` se debe verificar que el makfile contenga la siguiente línea

```sh
CC=mpicc#= compiler
XC=mpic++#= C++ compiler
```

#### Pasos para compilar correctamente el programa con este makefile

Abra la ruta del archivo desde la terminal, escriba los siguientes comandos:

```sh
make
```

En caso de querer correr el programa con una entrada especifica debe ser de la siguiente forma:

```sh
mpiexec -np 3 bin/heat_transfer_simulation_mpi tests/job002/job002.txt
```

Para correr con mas procesos se debe sustituir el 3 por la cantidad que se quiera.

Si se desea probar otros inputs, simplemente se debe cambiar el nombre del txt.

Para realizar las mediciones de tiempo se uso `chrono`.

```c
auto program_end_time = std::chrono::high_resolution_clock::now();
std::chrono::duration<double> program_duration = program_end_time - program_start_time;
```

```c
clock_gettime(CLOCK_MONOTONIC, &end);
double seconds = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
printf("Tiempo transcurrido: %.4f segundos\n", seconds);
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

### Realizacion de pruebas

Para realizar las pruebas se uso el caso `job010` ya que es uno de los que es bastante exigente. Ademas el programa serial fue compilado con `make asan` y tambien se probo `memcheck` y ninguno notifico niguna fuga de memoria.

## **Comparaciones de rendimiento**

Despues de realzar las pruebas, con el `job010.txt` se obtuvieron los siguientes reultados, a los cuales se les saco el Speedup y la ediciencia

| Test File | Version   | Threads | Duración (s) | Speedup | Eficiencia |
|-----------|-----------|---------|--------------|---------|------------|
| job010    | Serial    | 1       | 1645.44      | 1.00    | 1.00       |
| job010    | OMP       | 8       | 597.73       | 2.75    | 0.34       |
| job010    | MPI       | 1       | 2036.13      | 0.81    | 0.10       |

### Referencias

‌[GeeksforGeeks. (2017, October 27). Basics of File Handling in C. GeeksforGeeks; GeeksforGeeks.](https://www.geeksforgeeks.org/basics-file-handling-c/)

## Readme especifico

Para comprender de una mejor forma el problema se puede ver el [README de diseño](/heat_transfer_simulation_hybrid/design/readme.md)
