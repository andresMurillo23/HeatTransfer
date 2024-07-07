# Avance 2.1: Simulación serial

....
bin/heat_transfer_simulation_2.1 tests/job001/job001.txt

agregar ref a geeks for geeks

## Compilar

```sh
bin/heat_transfer_simulation_2.1 tests/job001/job001.txt
```

## Salida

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

## Memcheck funciona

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
