# Práctica Final Integradora - Análisis y Diseño de Algoritmos (ADA)

**Universidad EAFIT - 2026/01**  
**Autores:** Montoya & Serpa

## Descripción

Sistema integrado en C++17 que resuelve tres subproblemas de optimización utilizando datos reales del dataset [Telco Customer Churn](https://www.kaggle.com/datasets/blastchar/telco-customer-churn) (7,043 registros).

### Módulo A: Procesamiento de Solicitudes (Divide y Vencerás)
- **MergeSort** descendente por `tenure` — O(n log n), estable
- **Búsqueda Binaria Recursiva** por valor de antigüedad — O(log n)
- Análisis empírico de tiempos para n = {1000, 3500, 7043}

### Módulo B: Red de Mínimo Costo (Algoritmo Codicioso)
- Construcción de grafo completo de **20 nodos** (agrupaciones de clientes)
- **Kruskal** con **Union-Find** (unión por rango + compresión de caminos)
- Justificación teórica: Lema del Corte

### Módulo C: Asignación de Ancho de Banda (Programación Dinámica)
- **Mochila 0-1** con capacidad W = 500
- Tabulación bottom-up + Backtracking para reconstruir solución
- Análisis de pseudopolinomialidad y comparación Greedy vs DP

## Estructura del Proyecto

```
ADA_Practica_Final/
├── src/
│   ├── main.cpp           # Pipeline principal con menú interactivo
│   ├── Customer.h         # Estructura de datos del cliente
│   ├── Timer.h            # Utilidad para medir tiempos
│   ├── CSVParser.h/cpp    # Parser del dataset CSV
│   ├── ModuloA.h/cpp      # MergeSort + Búsqueda Binaria
│   ├── ModuloB.h/cpp      # Kruskal MST con Union-Find
│   └── ModuloC.h/cpp      # Mochila 0-1 (DP)
├── data/
│   └── WA_Fn-UseC_-Telco-Customer-Churn.csv  (descargar de Kaggle)
├── results/               # Archivos de salida generados
├── Makefile
└── README.md
```

## Requisitos

- **Compilador:** g++ con soporte para C++17 (MinGW en Windows o GCC en Linux)
- **Dataset:** Descargar de [Kaggle](https://www.kaggle.com/datasets/blastchar/telco-customer-churn)

## Compilación y Ejecución

```bash
# Compilar
make

# O manualmente:
g++ -std=c++17 -O2 -Wall -o practica_final src/main.cpp src/CSVParser.cpp src/ModuloA.cpp src/ModuloB.cpp src/ModuloC.cpp

# Ejecutar
./practica_final       # Linux
practica_final.exe     # Windows
```

## Uso

El programa presenta un menú interactivo:

```
1. Ejecutar Pipeline Completo (A -> B -> C)
2. Módulo A: Divide y Vencerás (MergeSort)
3. Módulo B: Codicioso (Kruskal MST)
4. Módulo C: Prog. Dinámica (Mochila 0-1)
0. Salir
```

La opción 1 ejecuta los tres módulos secuencialmente, donde la salida de cada módulo alimenta al siguiente (pipeline).

## Salida

Los resultados se guardan en la carpeta `results/`:
- `moduloA_output.txt` — Tiempos de MergeSort, arreglo ordenado, búsquedas binarias
- `moduloB_output.txt` — Agrupaciones, grafo completo, MST de Kruskal
- `moduloC_output.txt` — Items de la mochila, solución óptima DP, análisis Greedy vs DP
