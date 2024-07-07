# Avance 2.1: Simulación serial

En el contexto del problema de Transferencia de Calor, se ha desarrollado una implementación inicial que aborda la versión secuencial del problema, conforme se describe en el archivo principal de documentación del proyecto.

La sección 1.3.3 de la implementación aborda la mejora del rendimiento mediante la introducción de simulaciones concurrentes utilizando OpenMP (Open Multi-Processing). OpenMP facilita la programación paralela en sistemas de memoria compartida, permitiendo que múltiples hilos de ejecución trabajen simultáneamente en tareas específicas de la simulación.

La combinación de la versión secuencial y la implementación concurrente con OpenMP permite abordar eficazmente el problema de Transferencia de Calor, maximizando el uso de recursos computacionales disponibles y optimizando el tiempo de ejecución global del sistema.

Para mas informacion sobre la descripcion del problema:
[readme principal](/README.md)

## Manual de usuario

### Compilar

```sh
bin/heat_transfer_simulation_2.1 tests/job001/job001.txt
```

Para compilar programa de pruebas

- Cambiar en el makefile

SRC=comparatorProgram

- Despues ejecutar

Argumentos

1. Archivo .bin que se desea comparar
2. Archivo .bin que se desea comparar
3. Epsilon para problemas de precisión que presenta la aritmética flotante

```sh
bin/heat_transfer_simulation_2.1 tests/job001/plate001-2.bin tests/job001b/plate001-2.bin 1e-6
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

## Prubas

### Memcheck

```sh
andres@andres-virtual-machine:~/Desktop/gis/heat_engineers/heat_transfer_simulation_2.1$ valgrind --tool=memcheck --leak-check=full --track-origins=yes bin/heat_transfer_simulation_2.1 tests/job001/job001.txt
==15109== Memcheck, a memory error detector
==15109== Copyright (C) 2002-2017, and GNU GPL'd, by Julian Seward et al.
==15109== Using Valgrind-3.18.1 and LibVEX; rerun with -h for copyright info
==15109== Command: bin/heat_transfer_simulation_2.1 tests/job001/job001.txt
==15109== 
Opening file: tests/job001/job001.txt
Preparing simulation for: plate001.bin
Preparing simulation for: plate001.bin
Preparing simulation for: plate001.bin
Output generated in folder: tests/job001/
All simulations completed successfully.
==15109== 
==15109== HEAP SUMMARY:
==15109==     in use at exit: 0 bytes in 0 blocks
==15109==   total heap usage: 106 allocs, 106 frees, 153,264 bytes allocated
==15109== 
==15109== All heap blocks were freed -- no leaks are possible
==15109== 
==15109== For lists of detected and suppressed errors, rerun with: -s
==15109== ERROR SUMMARY: 0 errors from 0 contexts (suppressed: 0 from 0)
```

## Análisis de rendimiento

Para la medicion de tiempos para analizar el rendimiento de la version serial e incluyendo Open MP.

## Referencias

agregar ref a geeks for geeks
