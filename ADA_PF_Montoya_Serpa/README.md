# Práctica Final ADA - Montoya & Serpa

**Universidad EAFIT - 2026/05**  
**Autor:** Sebastian Montoya Serpa

## Descripción

Sistema integrado en C++17 que resuelve tres subproblemas de optimización utilizando datos reales del dataset [Telco Customer Churn](https://www.kaggle.com/datasets/blastchar/telco-customer-churn) (7,043 registros).

## Estructura del Proyecto

El proyecto sigue estrictamente la estructura requerida:

```
ADA_PF_Montoya_Serpa/
├── src/                   # Código fuente organizado por lógica
│   ├── main.cpp           # Orquestador del pipeline completo
│   ├── parser.cpp/hpp     # Lectura y parseo del CSV
│   ├── mergesort.cpp/hpp  # Implementación de MergeSort
│   ├── binary_search.cpp/hpp # Búsqueda Binaria Recursiva
│   ├── graph.cpp/hpp      # Estructuras de Grafo y Union-Find
│   ├── kruskal.cpp/hpp    # Algoritmo de Kruskal (Codicioso)
│   ├── knapsack.cpp/hpp   # Algoritmo de Mochila 0-1 (Prog. Dinámica)
│   └── timer.hpp          # Utilidad de medición de tiempo
├── data/                  # Carpeta de datos
│   └── WA_Fn-UseC_-Telco-Customer-Churn.csv
├── results/               # Resultados generados por el programa
│   ├── solicitudes_ordenadas.csv
│   ├── busquedas_A.txt
│   ├── mst_red.txt
│   └── asignacion_bw.txt
├── report/                # Informe técnico
│   └── Informe.pdf
├── Makefile               # Script de compilación automática
├── README.md              # Instrucciones
└── RESULTADOS.md          # Resumen de resultados transcritos
```

## Compilación y Ejecución

Para compilar el proyecto, use el comando `make` en la raíz del proyecto:

```bash
make
```

Para ejecutar el programa:

```bash
./practica_final.exe
```

## Resultados

Los resultados detallados de las ejecuciones se encuentran consolidados en el archivo `RESULTADOS.md` y en la carpeta `results/`. El análisis teórico completo se encuentra en `report/Informe.pdf`.
