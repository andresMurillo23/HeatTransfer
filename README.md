# Transferencia de calor

## Descripcion del Problema

El programa simula la transferencia de calor y el equilibrio térmico en una lámina, representada como una matriz bidimensional con R filas y C columnas. Cada celda de la matriz tiene una temperatura que puede variar con el tiempo.

![Image](common/images/proy2.svg)

La fórmula para actualizar la temperatura $T_{i,j}^{k+1}$ de una celda en el siguiente estado es:

$$T_{i,j}^{k+1} = T_{i,j}^k + \frac{\Delta t \cdot \alpha}{h^2} (T_{i-1,j}^k + T_{i,j+1}^k + T_{i+1,j}^k + T_{i,j-1}^k - 4T_{i,j}^k)$$

La fórmula para actualizar la temperatura $T_{i,j}^{k+1}$ es:

$$T_{i,j}^{k+1} = T_{i,j}^k + \frac{\Delta t \cdot \alpha}{h^2} (T_{i-1,j}^k + T_{i,j+1}^k + T_{i+1,j}^k + T_{i,j-1}^k - 4T_{i,j}^k)$$

La transferencia de energía se rige por:

1. Energía recibida: $T_{i-1,j}^k + T_{i,j+1}^k + T_{i+1,j}^k + T_{i,j-1}^k$
2. Energía perdida: $-4T_{i,j}^k$
3. Dependencia del área: $h^2$
4. Proporcionalidad al tiempo: $\Delta t$
5. Difusividad térmica: $\alpha$

La simulación continúa hasta alcanzar el equilibrio térmico, determinado por $\epsilon$.

Para más detalles ver el [enunciado del profesor Jeisson](https://jeisson.ecci.ucr.ac.cr/concurrente/2022b/proyectos/heat/).

## Integrantes

* **Autor:** ANDRES MURILLO MURILLO
* **Carnet:** C15424
* **Autor:** ISABELLA RODRIGUEZ SANCHEZ
* **Carnet:** C26701
* **Autor:** TATIANA PARAMO LOPEZ
* **Carnet:** C25795
