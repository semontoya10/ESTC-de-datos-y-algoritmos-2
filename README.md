# Proyecto 1: Análisis de Algoritmos - Fuerza Bruta y Backtracking
**Autor:** Sebastián Montoya Serpa  
**Fecha:** Marzo de 2026

 entrega de proyecto práctico 1. 
Aquí vas a encontrar código bien comentado y hecho "a mano", donde exploro cómo resolver problemas difíciles utilizando dos enfoques muy distintos: **Fuerza Bruta** y **Backtracking**. 

He diseñado el código para que no solo resuelva los problemas, sino que *muestre e imprima* exactamente lo que está pasando tras bambalinas, para que sea súper fácil de entender al evaluarlo.

---

## ¿De qué trata este proyecto?

El repositorio contiene dos archivos fuente principales en C++, cada uno asociado a un ejercicio específico:

### Ejercicio 1: Permutaciones con Restricciones (`ejercicio1_fuerza_bruta.cpp`)
- **El Reto:** Dado un conjunto de `n` números, buscar todas las formas posibles de organizarlos (sus permutaciones), con la condición de que en la secuencia final siempre se cumpla que `P[i] <= 2 * P[i+1]`.
- **Cómo lo resolví:** Usando pura **Fuerza Bruta**. El algoritmo genera de manera exhaustiva *todas* las `n!` opciones posibles (usando la herramienta estándar `next_permutation` para garantizar que no quede ninguna por fuera) y luego "pasa el filtro".
- **Lo que aprendemos aquí:** La Fuerza Bruta es ciega. Como no analiza el problema a medias, tiene que evaluar los cientos de miles (o millones) de permutaciones. Es ideal para ver cómo el tiempo de ejecución "explota" a partir de `n=12`.

### Ejercicio 2: Coloración de Grafos con k Colores (`ejercicio2_backtracking.cpp`)
- **El Reto:** Dado un grafo no dirigido con `n` vértices y `m` aristas, y un número `k` de colores, asignar colores a los vértices de tal forma que ningún par de vértices vecinos tenga el mismo color. Se usa una matriz de adyacencia para representar el grafo.
- **Cómo lo resolví:** Implementé **ambos enfoques** en el mismo archivo para ponerlos a competir:
  - **Backtracking:** Asigna colores vértice por vértice. **Poda:** si el color genera conflicto con un vecino ya coloreado, descarta esa rama de inmediato sin seguir explorando.
  - **Fuerza Bruta:** Prueba las `k^n` combinaciones posibles de colores y verifica cada una completa.
- **Lo que imprime el programa:**
  1. La primera coloración válida encontrada (formato `color[v] = c`).
  2. El total de k-coloraciones válidas distintas.
  3. Verificación de que ambos enfoques dan el mismo conteo.
  4. Tabla comparativa de tiempos y nodos explorados en 2 grafos distintos (Ciclo C4 y Grafo Completo K4).
  5. Porcentaje de reducción por poda del Backtracking vs Fuerza Bruta.

---

## Teoría en 1 Minuto: Explicación Simple

Si te preguntas conceptualmente cuál es la gran diferencia, imagínate que perdiste tus llaves en un laberinto gigante:

 **Fuerza Bruta:** Caminarías por la ruta número 1 hasta el final. Luego vuelves a la entrada, caminas por la ruta 2 hasta el final. Así con todas. Al final, miras cuáles rutas te llevaron a la salida correcta. ¡Es súper ineficiente porque pierdes tiempo en rutas que sabías que estaban bloqueadas desde el principio!
 **Backtracking:** Usas lógica. Caminas por el pasillo y apenas ves que es un callejón sin salida (esto se llama **Poda**), te devuelves de inmediato y pruebas otro pasillo. Vas construyendo tu escape paso a pasito.

---

## Guía Rápida para Compilar y Probar

Los archivos están listos para compilar en cualquier entorno con GCC (MinGW en Windows o g++ nativo en Linux/Mac). 

**Para compilar por consola:**
```bash
# Compilamos el Ejercicio 1
g++ -std=c++17 -O2 -Wall -o ej1.exe ejercicio1_fuerza_bruta.cpp

# Compilamos el Ejercicio 2
g++ -std=c++17 -O2 -Wall -o ej2.exe ejercicio2_backtracking.cpp
```

**Para correr:**
```bash
ej1.exe
ej2.exe
```

> **Nota sobre el Ejercicio 2:** Al abrirlo, el sistema ejecutará pruebas predefinidas solas (Ciclo C4 y Grafo Completo K4) para que veas el formato de la tabla de comparación. Después de eso, se abre el Modo Interactivo donde tú mismo construyes un grafo escribiendo los vértices, aristas y cuántos colores quieres usar.

---
*Hecho con dedicación para el curso de Análisis y Diseño de Algoritmos.*
