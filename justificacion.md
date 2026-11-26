# Justificación de órdenes — Obligatorio 2

**Integrantes:** Marcos Coszion (332945), Luca Bruni (346902)

## Ejercicio 6

Exigencia: estrategia greedy. Tiempo O(N) peor caso y espacio O(N), siendo N la cantidad de placas.

Como los valores de las placas están acotados entre 0 y 1000, se usa un vector de conteo de tamaño 1001 en lugar de ordenar. Leer las N placas y contarlas cuesta O(N). Recorrer los valores de 1000 a 0 para armar la mitad izquierda y para elegir la placa central cuesta O(1001) = O(1), ya que es una constante que no depende de N, más O(N) por las placas que se copian a la mitad izquierda. Imprimir la mitad izquierda, el centro y el espejo cuesta O(N). Total: O(N) en el peor caso.

Espacio: la mitad izquierda guarda a lo sumo N/2 valores, O(N), y el vector de conteo ocupa O(1001) = O(1). Total: O(N).

## Ejercicio 7

Exigencia: dividir y conquistar. Tiempo O(N log N) peor caso y espacio O(N).

Se usa un mergesort iterativo: en cada pasada se combinan bloques vecinos ya ordenados de tamaño 1, 2, 4, ..., por lo que hay ⌈log₂ N⌉ pasadas. En cada combinación, antes del merge, se cuentan las remontadas entre las dos mitades con dos punteros: como ambas mitades están ordenadas, el puntero de la derecha nunca retrocede, así que el conteo cuesta O(largo del bloque), igual que el merge. Cada pasada recorre los N elementos un número constante de veces, O(N), por lo que el total es O(N log N) en el peor caso.

Espacio: el arreglo de dorsales y un arreglo auxiliar para el merge, ambos de tamaño N. Al no haber recursión, no se usa pila adicional. Total: O(N). El total de remontadas se guarda en long long porque puede superar el rango de int.

## Ejercicio 8

Exigencia: programación dinámica con tabulación. Tiempo y espacio O(N · W · L₀ · L₁ · L₂ · L₃).

La tabla tiene una celda por estado (i, w, a, b, c, d): los primeros i productos, peso máximo w y cupos a, b, c, d por categoría. Son (N+1) · (W+1) · (L₀+1) · (L₁+1) · (L₂+1) · (L₃+1) celdas, guardadas en un único arreglo. Cada celda se llena una sola vez con los for anidados, y su cálculo es O(1): se compara la opción de no tomar el producto con la de tomarlo (si entra en el peso y su categoría tiene cupo), y ambas leen una celda de la fila anterior. La posición de cada celda se obtiene en O(1) con los "pasos" por categoría. Total: O(N · W · L₀ · L₁ · L₂ · L₃) en tiempo.

Espacio: se guarda la tabla completa, que es justamente O(N · W · L₀ · L₁ · L₂ · L₃).

## Ejercicio 9

Exigencia: programación dinámica con memoización. Tiempo O(K²) peor caso y espacio O(K²).

El estado es (ronda, diferencia, bailoAnterior), con ronda entre 0 y K, diferencia entre 0 y K (A nunca queda abajo y como mucho hace K goles) y bailoAnterior en {0, 1}. Hay (K+1) · (K+1) · 2 estados. Gracias a la memoización, cada estado se calcula una sola vez: en las siguientes llamadas se devuelve el valor guardado en O(1). Calcular un estado cuesta O(1) sin contar las llamadas recursivas, ya que evalúa dos opciones (bailar o no bailar). Total: O(K²) en tiempo.

Espacio: la tabla memo ocupa (K+1) · (K+1) · 2 = O(K²), y la pila de recursión tiene profundidad K, O(K). Total: O(K²).

## Ejercicio 10

Sin restricciones de órdenes. La letra exige backtracking con podas. Se aplican tres: dígito ya usado, cero en la primera letra de una palabra de más de una cifra, y columnas de la derecha que no cierran (la suma parcial debe ser múltiplo de 10^k al completar las k primeras columnas). En el peor caso se exploran las asignaciones de hasta 10 dígitos a 10 letras, O(10!) por acertijo, pero las podas descartan la gran mayoría de las ramas.