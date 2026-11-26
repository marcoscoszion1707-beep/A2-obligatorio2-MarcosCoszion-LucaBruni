# Bitácora — Obligatorio 2

**Integrantes:** Marcos Coszion (332945), Luca Bruni (346902)

## 2026-11-21 — En conjunto
**Ejercicio 6**
- Como las placas están acotadas (0 a 1000), usamos un arreglo de frecuencias en vez de ordenar.
- Para armar el palíndromo, cada par de placas iguales va a ambos lados. Recorremos los números de mayor a menor para llenar la mitad izquierda. El mayor número con cantidad impar queda como placa central, y la mitad derecha es el espejo de la izquierda. Se va de mayor a menor porque, entre los carteles de largo máximo, se pide el que tenga el número más grande en la primera posición donde difieren. Poner los números grandes lo más a la izquierda posible lo garantiza.
- Complejidad: O(N + V), con V = 1000.
- Duda: si la salida llevaba un espacio al final de la línea. Revisamos los .out de la cátedra: no lleva, así que imprimimos el separador solo entre números.
- Casos de prueba: pasan los 15 de la cátedra.

## 2026-11-21 — En conjunto
**Ejercicio 7**
- Hay que contar los pares (i, j) con i < j tales que dorsal[i] > 2 * dorsal[j]. Comparar todos los pares sería O(n²).
- Implementamos un merge sort iterativo (de abajo hacia arriba). Antes de mezclar cada par de bloques, contamos con dos punteros las remontadas entre ambas mitades, aprovechando que ya están ordenadas. Complejidad: O(n log n).
- Usamos long long para el total porque la cantidad de pares puede ser grande.
- Duda: la versión recursiva del mergesort necesita una función aparte. Elegimos la iterativa (bloques de 1, 2, 4, ...) para dejar la lógica en el main. Es el mismo dividir y conquistar, recorrido de abajo hacia arriba.
- 2 * dorsal llega como mucho a 2·10^6, así que entra en int. Solo el total necesita long long.
- Casos de prueba: pasan los 18 de la cátedra.

## 2026-11-22 — En conjunto
**Ejercicio 8**
- Es una mochila con restricciones extra: peso máximo y un límite de productos por cada una de las 4 categorías.
- Estado de la DP: (productos considerados, peso disponible, cupo disponible por categoría). Como son 4 categorías, codificamos el vector de cupos en un único índice con "pasos" (como cambio de base).
- Transición: no tomar el producto, o tomarlo si entra por peso y su categoría tiene cupo. La respuesta está en el estado con todos los límites completos.
- Tiempo y memoria: O(n · W · ∏(límite + 1)).
- Duda: cómo guardar una tabla de 6 dimensiones, con new anidado harían falta millones de punteros, así que la guardamos aplanada en un solo arreglo (como una matriz guardada por filas).
- La letra pide orden espacial O(n · W · ∏(límite + 1)), por eso guardamos la tabla completa y no solo dos filas.
- Casos de prueba: pasan los 15 de la cátedra.

## 2026-11-23 — En conjunto
**Ejercicio 9**
- Recursión con memoización. Estado: (ronda, diferencia, si se bailó en la ronda anterior).
- En cada ronda se suma convierteA[ronda] a la diferencia. Si la diferencia es al menos 1 se puede bailar, lo que consume 1 y suma los likes de esa ronda (la mitad si ya se bailó en la ronda anterior). Se toma el máximo entre bailar y no bailar.
- La tabla es de (n+1) × (n+1) × 2, o sea O(n²).
- "Diferencia" es goles de A menos goles de B antes del tiro de A de esa ronda. Nunca es negativa porque A no puede quedar abajo, y como mucho vale n, por eso la tabla es (n+1) × (n+1) × 2.
- Duda: primero lo hicimos con un TAD para contener la recursión, después vimos que no hacía falta y lo dejamos con una función recursiva y un arreglo memo de tres dimensiones.
- Casos de prueba: pasan los 31 de la cátedra.

## 2026-11-23 — En conjunto
**Ejercicio 10**
- Backtracking. Convertimos la ecuación en una suma ponderada: cada letra tiene un coeficiente y una asignación es válida si la suma da 0.
- Numeramos las letras por orden de aparición, columna por columna desde las unidades. Poda: al terminar de asignar las letras de las primeras k columnas, la suma parcial tiene que ser divisible por 10^k.
- Restricciones: dígitos distintos y la letra inicial de una palabra de más de una cifra no puede ser 0.
- Entre las soluciones, nos quedamos con la menor (primero el resultado, luego los sumandos en orden). Confirmado con la letra: menor resultado, si empata, menor primer sumando, y así con los siguientes.
- Los valores van en long long porque con 10 cifras se pasa del rango de int.
- El chequeo final es suma == 0 exacta, porque con 5 sumandos el total puede tener más cifras que las palabras.
- Casos de prueba: pasan los 36 de la cátedra.

## 2026-11-25 a 2026-11-26 — Uso de IA
- Herramienta: Claude (Anthropic).
- Qué se consultó: se le pidió la revisión de la solución de los ejercicios 8 y 10.
- Qué hicimos con la respuesta: Verificamos que cumpliera con lo solicitado y con los estándares del curso, para luego modificar nuestra propia solución en caso de ser necesario.