# Sección 1.3.2: Programa de pruebas

Se desarrolla una herramienta adicional, cuya función es comparar dos archivos binarios que contienen matrices de datos de temperatura. Este programa debe recibir tres argumentos en línea de comandos:

- El nombre del primer archivo a comparar.

- El nombre del segundo archivo a comparar.

- Un valor de sensitividad (épsilon).

El programa debe determinar si las matrices en ambos archivos son prácticamente iguales o no, basándose en la comparación celda por celda.

El programa lee ambos archivos binarios y verificar que las matrices tengan las mismas dimensiones.
Si las dimensiones coinciden, el programa debe comparar cada celda de ambas matrices.
Las celdas contienen temperaturas representadas como números flotantes de doble precisión.

La comparación se realiza evaluando si la diferencia absoluta entre cada pareja de celdas es menor que el valor de épsilon proporcionado. Si la diferencia es menor que épsilon, las celdas se consideran iguales.

## Manual de usuario

### Construcción y Ejecución

Este programa está escrito en C, asegurando compatibilidad y rendimiento. Para compilarlo, necesitarás un compilador de C como GCC. Es posible compilar usando el makefile que esta dentro del directorio, pero tambien puede ser descargado en:

[MakeFile Profesor Jeisson](https://jeisson.ecci.ucr.ac.cr/misc/Makefile)

#### Para compilar programa de pruebas

Descripción de los Parámetros

1. Archivo .bin que se desea comparar
2. Archivo .bin que se desea comparar
3. Epsilon para problemas de precisión que presenta la aritmética flotante

Abra la ruta del archivo desde la terminal, escriba los siguientes comandos:

```sh
make
```

```sh
bin/analyzer tests/job001/plate001-2.bin tests/job001b/plate001-2.bin 1e-6
```

### Salidas esperadas

```sh
Files are identical within the given epsilon.
```

```sh
Files have different dimensions.
```

```sh
Files differ at cell (1, 1): 4.51092 vs 6.25097
```

Donde `(1,1)` indica la celda diferente y `4.51092 vs 6.25097` los valores de temperatura significativamente diferentes

## Especificaciones del problema

Para comprender de una mejor la implementación del problema se puede ver el [pseudocodigo de diseño](/analyzer/design/comparator.pseudo)
