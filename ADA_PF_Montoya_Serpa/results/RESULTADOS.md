# Resultados del Pipeline - Práctica Final ADA

Este documento consolida los resultados obtenidos tras la ejecución del pipeline completo de los tres módulos sobre el dataset de Telco Customer Churn (7,043 registros).

**Tiempo total del pipeline:** 133.93 ms

---

## Módulo A — Divide y Vencerás (MergeSort + Búsqueda Binaria)

### Análisis empírico de tiempos:
| n | Tiempo (ms) | n·log₂(n) |
|---|---|---|
| 1,000 | 5.48 | 9,966 |
| 3,500 | 17.16 | 41,206 |
| 7,043 | 36.85 | 90,023 |

**Ordenamiento:** 7,043 registros ordenados descendente por `tenure` -> ✅ CORRECTO

### Top 5 clientes con más antigüedad (tenure=72 meses):
| # | CustomerID | Tenure | Monthly $ | Total $ | Churn |
|---|---|---|---|---|---|
| 1 | 5248-YGIJN | 72 | $90.25 | $6,369.45 | No |
| 2 | 6234-RAAPL | 72 | $99.90 | $7,251.70 | No |
| 3 | 5954-BDFSG | 72 | $107.50 | $7,853.70 | No |
| 4 | 0526-SXDJP | 72 | $42.10 | $2,962.00 | No |
| 5 | 9848-JQJTX | 72 | $100.90 | $7,459.05 | No |

### Búsqueda binaria recursiva:
| Tenure buscado | Índice | Ocurrencias | Tiempo |
|---|---|---|---|
| 72 | 0 | 362 | 0.0006 ms |
| 48 | 2,239 | 64 | 0.0002 ms |
| 36 | 3,001 | 50 | 0.0002 ms |
| 12 | 4,857 | 117 | 0.0003 ms |
| 1 | 6,419 | 613 | 0.0003 ms |
| 0 | 7,032 | 11 | 0.0001 ms |

---

## Módulo B — Codicioso: Kruskal MST

### 20 grupos de clientes (agrupados por tenure descendente):
*(Muestra representativa de los grupos extremos e intermedios)*

| Grupo | Clientes | Avg Tenure | Avg Monthly $ | Avg Total $ |
|---|---|---|---|---|
| G0 | 353 | 72.0 | $80.97 | $5,833.70 |
| G9 | 352 | 31.4 | $68.78 | $2,154.49 |
| G14 | 352 | 10.3 | $59.00 | $605.05 |
| G19 | 352 | 1.0 | $50.38 | $49.08 |

**MST con Kruskal** — 19 aristas, costo total: **$30.59**, tiempo: **0.009 ms**

### Las 5 conexiones más baratas en la red:
| Arista | Costo |
|---|---|
| G14 — G16 | $0.054 |
| G5 — G9 | $0.109 |
| G6 — G7 | $0.219 |
| G15 — G17 | $0.230 |
| G2 — G3 | $0.318 |

---

## Módulo C — Programación Dinámica: Mochila 0-1

**Capacidad W = 500 unidades de ancho de banda**

### Solución óptima (DP): 
**Valor = 1,684**, usando **96.4%** de la capacidad (482/500).

| Grupo | Tenure | Peso | Valor | Ratio v/w |
|---|---|---|---|---|
| G16 | ~5 meses | 270 | 589 | 2.18 |
| G17 | ~3 meses | 149 | 584 | 3.92 |
| G18 | ~1 mes | 63 | 511 | 8.11 |
| **TOTAL** | | **482/500** | **1,684** | |

### Análisis Greedy vs DP:
* **DP (óptimo):** valor = 1,684, peso = 482
* **Greedy:** valor = 1,599, peso = 261
* **Conclusión:** El Greedy fue **5% peor**. Esto confirma empíricamente que el problema de la Mochila 0-1 requiere Programación Dinámica (o algoritmos exhaustivos) para garantizar el óptimo global.
