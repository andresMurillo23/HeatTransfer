# Avance 2.1: Simulación serial

En el contexto del problema de Transferencia de Calor, se ha desarrollado una implementación inicial que aborda la versión secuencial del problema, conforme se describe en el archivo principal de documentación del proyecto.

La sección 1.3.3 de la implementación aborda la mejora del rendimiento mediante la introducción de simulaciones concurrentes utilizando OpenMP (Open Multi-Processing). OpenMP facilita la programación paralela en sistemas de memoria compartida, permitiendo que múltiples hilos de ejecución trabajen simultáneamente en tareas específicas de la simulación.

La combinación de la versión secuencial y la implementación concurrente con OpenMP permite abordar eficazmente el problema de Transferencia de Calor, maximizando el uso de recursos computacionales disponibles y optimizando el tiempo de ejecución global del sistema.

Para mas informacion sobre la descripcion del problema:
[README principal](/README.md)

## Manual de usuario

### Construcción y Ejecución

Este programa está escrito en C, asegurando compatibilidad y rendimiento. Para compilarlo, necesitarás un compilador de C como GCC. Es posible compilar usando el makefile que esta dentro del directorio, pero tambien puede ser descargado en:

[MakeFile Profesor Jeisson](https://jeisson.ecci.ucr.ac.cr/misc/Makefile)

```sh
bin/heat_transfer_simulation_2.1 tests/job001/job001.txt
```

#### Para compilar programa de pruebas

Para realizar la compilacion de ```comparator program``` se debe verificar que el makfile contenga la siguiente línea

```sh
SRC=comparatorProgram
```

Descripción de los Parámetros

1. Archivo .bin que se desea comparar
2. Archivo .bin que se desea comparar
3. Epsilon para problemas de precisión que presenta la aritmética flotante

Abra la ruta del archivo desde la terminal, escriba los siguientes comandos:

```sh
make
```

```sh
bin/heat_transfer_simulation_2.1 tests/job001/plate001-2.bin tests/job001b/plate001-2.bin 1e-6
```

#### Para compilar simulacion con omp

Para realizar la compilacion de ```omp``` se debe verificar que el makfile contenga la siguiente línea

```sh
FLAGS=$(strip -Wall -Wextra -fopenmp $(DEFS))
```

Descripción de los Parámetros

1. Archivo de entrada
2. Número de hilos con los que se desea trabajar

En caso de omitirse la cantidad de hilos se supone la cantidad de CPU disponibles en el equipo donde corre el programa.

Abra la ruta del archivo desde la terminal, escriba los siguientes comandos:

```sh
make
```

En caso de querer correr el programa con un número de hilos especifico debe ser de la siguiente forma:

```sh
bin/heat_transfer_simulation_2.1 tests/job001/job001.txt 5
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

## **Comparaciones de rendimiento**

Despues de realzar las pruebas, con el `job010.txt` se obtuvieron los siguientes reultados, a los cuales se les saco el Speedup y la ediciencia

| Test File | Version   | Threads | Duración (s) | Speedup | Eficiencia |
|-----------|-----------|---------|--------------|---------|------------|
| job010    | Serial    | 1       | 1645.44      | 1.00    | 1.00       |
| job010    | OMP       | 8       | 597.73       | 2.75    | 0.34       |

### Análisis del Gráfico de Comparación de Rendimiento

![image](design/Diagrams/graph2.svg)

El gráfico muestra una comparación del rendimiento de dos implementaciones del problema de las sumas de Goldbach: Serial y Concurrente OpenMP. Las métricas comparadas son el speedup y la eficiencia.

#### Implementación Serial

La implementación serial, como referencia, tiene un speedup de 1.00 y una eficiencia de 1.00. Esto significa que no hay mejoras en el rendimiento, ya que esta es la versión base contra la cual se comparan las otras implementaciones. La línea de speedup y eficiencia comienza en este punto, mostrando el rendimiento estándar sin paralelización.

#### Implementación Concurrente OpenMP

La implementación concurrente utilizando OpenMP muestra un speedup de aproximadamente 2.75. Esto indica que esta versión es 2.75 veces más rápida que la implementación serial. Sin embargo, la eficiencia de esta implementación es de 0.34, lo que significa que solo se está aprovechando el 34% de la capacidad total disponible. Esta baja eficiencia puede ser atribuida a la sobrecarga de la gestión de hilos y la sincronización entre ellos, lo cual es un costo inherente a la paralelización.

### Comparaciones y Observaciones

El gráfico revela que la implementación OpenMP mejora significativamente el tiempo de ejecución en comparación con la implementación serial, como se indica por el aumento en el speedup. Sin embargo, esta mejora en el tiempo de ejecución no se traduce en una alta eficiencia, reflejando una subutilización de los recursos disponibles.

- **Speedup (línea azul)**: La línea de speedup para OpenMP muestra un incremento significativo a 2.75 en comparación con la línea base serial, indicando una mejora en el rendimiento.
- **Eficiencia (línea roja)**: La línea de eficiencia para OpenMP muestra una disminución a 0.34, lo que sugiere que, aunque la implementación paralelizada reduce el tiempo de ejecución, no utiliza los recursos de manera óptima.

### Conclusión

El análisis muestra que la implementación Concurrente OpenMP ofrece una mejora sustancial en el tiempo de ejecución en comparación con la implementación serial. Sin embargo, esta mejora viene con una eficiencia relativamente baja, debido a la sobrecarga adicional de la gestión de hilos. Esto sugiere que, mientras OpenMP puede ser eficaz para reducir el tiempo de ejecución, hay margen para optimizar la eficiencia en el uso de los recursos.

Este análisis proporciona una visión clara de las fortalezas y debilidades de la implementación Concurrente OpenMP en comparación con la implementación Serial, guiando la elección de la implementación adecuada según las necesidades específicas de rendimiento y eficiencia.

### Referencias

‌[GeeksforGeeks. (2017, October 27). Basics of File Handling in C. GeeksforGeeks; GeeksforGeeks.](https://www.geeksforgeeks.org/basics-file-handling-c/)

## Readme especifico

Para comprender de una mejor forma el problema se puede ver el [README de diseño](/heat_transfer_simulation_2.1/design/readme.md)
