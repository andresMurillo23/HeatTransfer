# Proyecto 2: Transferencia de Calor

## Descripción del Problema

El programa simula la transferencia de calor y el equilibrio térmico en una lámina, representada como una matriz bidimensional con R filas y C columnas. Cada celda de la matriz tiene una temperatura que puede variar con el tiempo.

![Image](common/images/proy2.svg)

La fórmula para actualizar la temperatura $T_{i,j}^{k+1}$ de una celda en el siguiente estado es:

$$T_{i,j}^{k+1} = T_{i,j}^k + \frac{\Delta t \cdot \alpha}{h^2} (T_{i-1,j}^k + T_{i,j+1}^k + T_{i+1,j}^k + T_{i,j-1}^k - 4T_{i,j}^k)$$

La transferencia de energía se rige por:

1. Energía recibida: $T_{i-1,j}^k + T_{i,j+1}^k + T_{i+1,j}^k + T_{i,j-1}^k$
2. Energía perdida: $-4T_{i,j}^k$
3. Dependencia del área: $h^2$
4. Proporcionalidad al tiempo: $\Delta t$
5. Difusividad térmica: $ \alpha$

La simulación continúa hasta alcanzar el equilibrio térmico, determinado por $\epsilon$.

El problema de la transferencia de calor en una lámina es una representación simplificada pero efectiva de cómo se distribuye el calor en materiales sólidos. Este fenómeno se puede observar en múltiples aplicaciones prácticas, desde la ingeniería de materiales hasta la climatización de edificios.

### Modelo Matemático

El modelo matemático utilizado en esta simulación se basa en la ecuación de calor en dos dimensiones. Esta ecuación describe cómo la temperatura en un punto de la lámina cambia con el tiempo debido a la conductividad térmica del material. La fórmula de actualización es una aproximación discreta de esta ecuación, aplicable en una rejilla de puntos que representa la lámina.

#### Parámetros del Modelo

- **Temperatura Inicial $(T_{i,j}^0)$**: La distribución de temperatura inicial en la lámina. Puede ser uniforme o variar en diferentes puntos de la matriz.
- **Paso de Tiempo (Δt)**: Un pequeño intervalo de tiempo durante el cual se calcula la evolución de la temperatura.
- **Difusividad Térmica (α)**: Una propiedad del material que indica la capacidad de conducir calor.
- **Distancia entre Celdas (h)**: Representa la resolución espacial de la simulación. Cuanto más pequeño sea h, más precisa será la simulación, pero también requerirá más cálculos.

### Dinámica de la Simulación

La simulación progresa iterativamente. En cada paso de tiempo, la temperatura de cada celda se actualiza según la fórmula dada, que tiene en cuenta las temperaturas de las celdas vecinas. Este proceso se repite hasta que se alcanza el equilibrio térmico, es decir, cuando los cambios de temperatura entre iteraciones sucesivas son menores que un umbral definido, ε.

### Aplicaciones y Relevancia

La simulación de transferencia de calor es crucial en diversas áreas:

- **Diseño de Dispositivos Electrónicos**: Para asegurar que los componentes no se sobrecalienten.
- **Ingeniería de Materiales**: Para estudiar cómo diferentes materiales conducen el calor.
- **Ciencias Ambientales**: Para modelar la difusión de calor en la superficie terrestre y en la atmósfera.

### Implementación Computacional

El programa está diseñado para ser implementado en C++ y paralelizado usando técnicas como OpenMP y MPI, permitiendo aprovechar múltiples núcleos y nodos de procesamiento para simular grandes láminas de manera eficiente.

Para más detalles sobre la implementación y los experimentos realizados, se puede consultar el [enunciado del profesor Jeisson](https://jeisson.ecci.ucr.ac.cr/concurrente/2022b/proyectos/heat/).

### Referencias

Para la seccion de mpi fue necesario emplear codigo de serialziacion y deserializacion, el cual fue hecho a base de:

 Stack Overflow En Español, (2016, Agosto 22). C++ puro en rutinas de serialización/deserialización. [https://es.stackoverflow.com/questions/21257/c-puro-en-rutinas-de-serializaci%C3%B3n-deserializaci%C3%B3n](https://es.stackoverflow.com/questions/21257/c-puro-en-rutinas-de-serializaci%C3%B3n-deserializaci%C3%B3n).

## Integrantes

- **Autor:** ANDRES MURILLO MURILLO

- **Carnet:** C15424

- **Autor:** ISABELLA RODRIGUEZ SANCHEZ

- **Carnet:** C26701

- **Autor:** TATIANA PARAMO LOPEZ

-**Carnet:** C25795
