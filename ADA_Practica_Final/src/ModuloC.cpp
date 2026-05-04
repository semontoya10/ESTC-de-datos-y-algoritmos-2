// =============================================================================
// ModuloC.cpp - Implementacion de Programacion Dinamica (Mochila 0-1)
// Tabulacion bottom-up + Backtracking para reconstruir solucion
// Practica Final Integradora - ADA 2026/01
// =============================================================================
#include "ModuloC.h"
#include "Timer.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <cmath>
#include <vector>
#include <numeric>

// =============================================================================
// CREAR ITEMS - Convierte los grupos en items para la mochila
// peso_i = round(avgTotalCharges)
// valor_i = round(avgMonthlyCharges * 10)
// =============================================================================
std::vector<KnapsackItem> ModuloC::crearItems(const std::vector<GroupInfo>& groups) {
    std::vector<KnapsackItem> items;

    for (const auto& g : groups) {
        KnapsackItem item;
        item.id = g.groupId;
        item.weight = static_cast<int>(std::round(g.avgTotalCharges));
        item.value = static_cast<int>(std::round(g.avgMonthlyCharges * 10));
        item.label = "G" + std::to_string(g.groupId)
                   + " (tenure~" + std::to_string(static_cast<int>(std::round(g.avgTenure))) + ")";
        items.push_back(item);
    }

    return items;
}

// =============================================================================
// KNAPSACK DP - Tabulacion + Backtracking
// Complejidad temporal: O(n * W)
// Complejidad espacial: O(n * W)
// NOTA: Este algoritmo es pseudopolinomial, ya que W no es polinomial
//       respecto al tamano de la entrada (log W bits).
// =============================================================================
std::pair<int, std::vector<int>> ModuloC::knapsackDP(const std::vector<KnapsackItem>& items, int W) {
    int n = items.size();

    // Tabla DP: dp[i][w] = maximo valor usando items 0..i-1 con capacidad w
    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(W + 1, 0));

    // Tabulacion bottom-up
    for (int i = 1; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            // Opcion 1: No incluir item i
            dp[i][w] = dp[i-1][w];

            // Opcion 2: Incluir item i (si cabe)
            if (items[i-1].weight <= w) {
                int withItem = dp[i-1][w - items[i-1].weight] + items[i-1].value;
                dp[i][w] = std::max(dp[i][w], withItem);
            }
        }
    }

    // Backtracking para reconstruir la solucion optima
    std::vector<int> selected;
    int w = W;
    for (int i = n; i > 0; i--) {
        if (dp[i][w] != dp[i-1][w]) {
            selected.push_back(i - 1); // indice del item seleccionado
            w -= items[i-1].weight;
        }
    }

    // Invertir para tener orden ascendente
    std::reverse(selected.begin(), selected.end());

    return {dp[n][W], selected};
}

// =============================================================================
// EJECUTAR - Pipeline del Modulo C
// =============================================================================
void ModuloC::ejecutar(const std::vector<GroupInfo>& groups,
                        const std::string& outputPath) {
    std::ofstream out(outputPath);
    const int W = 500; // Capacidad del ancho de banda

    std::cout << "\n========================================================" << std::endl;
    std::cout << "  MODULO C: Asignacion de Ancho de Banda" << std::endl;
    std::cout << "  Paradigma: Programacion Dinamica (Mochila 0-1)" << std::endl;
    std::cout << "========================================================\n" << std::endl;

    out << "========================================================\n";
    out << "  MODULO C: Asignacion de Ancho de Banda\n";
    out << "  Paradigma: Programacion Dinamica (Mochila 0-1)\n";
    out << "  Tabulacion bottom-up + Backtracking\n";
    out << "========================================================\n\n";

    // =========================================================================
    // PARTE 1: Crear items
    // =========================================================================
    auto items = crearItems(groups);

    out << "--- 1. Items para la Mochila (20 grupos) ---\n\n";
    out << "Capacidad W = " << W << " unidades de ancho de banda\n";
    out << "Peso w_i = round(avgTotalCharges)\n";
    out << "Valor v_i = round(avgMonthlyCharges * 10)\n\n";

    out << std::left << std::setw(8) << "Item"
        << std::setw(25) << "Etiqueta"
        << std::setw(12) << "Peso (w)"
        << std::setw(12) << "Valor (v)"
        << std::setw(12) << "v/w ratio" << "\n";
    out << std::string(69, '-') << "\n";

    std::cout << "  1. Items creados:" << std::endl;
    int totalWeightAll = 0;
    int totalValueAll = 0;
    int itemsFit = 0;

    for (const auto& item : items) {
        double ratio = (item.weight > 0) ? static_cast<double>(item.value) / item.weight : 0;
        out << std::left << std::setw(8) << item.id
            << std::setw(25) << item.label
            << std::setw(12) << item.weight
            << std::setw(12) << item.value
            << std::setw(12) << std::fixed << std::setprecision(4) << ratio << "\n";

        totalWeightAll += item.weight;
        totalValueAll += item.value;
        if (item.weight <= W) itemsFit++;

        std::cout << "     " << item.label
                  << " -> peso=" << item.weight
                  << ", valor=" << item.value << std::endl;
    }

    out << std::string(69, '-') << "\n";
    out << "Peso total de todos los items: " << totalWeightAll << "\n";
    out << "Valor total de todos los items: " << totalValueAll << "\n";
    out << "Items que caben individualmente (w_i <= W): " << itemsFit << "/" << items.size() << "\n";

    // =========================================================================
    // PARTE 2: Resolver con DP
    // =========================================================================
    std::cout << "\n  2. Resolviendo Mochila 0-1 (W=" << W << ")..." << std::endl;

    Timer tDP;
    auto [optimalValue, selectedIdx] = knapsackDP(items, W);
    double dpTime = tDP.elapsed();

    int totalWeight = 0;
    for (int idx : selectedIdx) {
        totalWeight += items[idx].weight;
    }

    std::cout << "     Valor optimo: " << optimalValue << std::endl;
    std::cout << "     Items seleccionados: " << selectedIdx.size() << "/" << items.size() << std::endl;
    std::cout << "     Peso usado: " << totalWeight << "/" << W << std::endl;
    std::cout << "     Tiempo DP: " << std::fixed << std::setprecision(4) << dpTime << " ms" << std::endl;

    out << "\n--- 2. Solucion Optima (DP Tabulacion + Backtracking) ---\n\n";
    out << "Valor optimo: " << optimalValue << "\n";
    out << "Items seleccionados: " << selectedIdx.size() << "/" << items.size() << "\n";
    out << "Peso total utilizado: " << totalWeight << "/" << W << " ("
        << std::fixed << std::setprecision(1) << (100.0 * totalWeight / W) << "% de capacidad)\n";
    out << "Tiempo de ejecucion: " << std::fixed << std::setprecision(4) << dpTime << " ms\n\n";

    out << "Items en la solucion optima:\n";
    out << std::left << std::setw(8) << "Item"
        << std::setw(25) << "Etiqueta"
        << std::setw(12) << "Peso"
        << std::setw(12) << "Valor" << "\n";
    out << std::string(57, '-') << "\n";

    for (int idx : selectedIdx) {
        out << std::left << std::setw(8) << items[idx].id
            << std::setw(25) << items[idx].label
            << std::setw(12) << items[idx].weight
            << std::setw(12) << items[idx].value << "\n";
    }
    out << std::string(57, '-') << "\n";
    out << std::left << std::setw(33) << "TOTAL:"
        << std::setw(12) << totalWeight
        << std::setw(12) << optimalValue << "\n";

    // =========================================================================
    // PARTE 3: Analisis - Por que falla el enfoque codicioso
    // =========================================================================
    out << "\n--- 3. Analisis: Greedy vs DP ---\n\n";
    out << "El enfoque codicioso (seleccionar por mayor ratio v/w) NO garantiza\n";
    out << "la solucion optima en Mochila 0-1 porque:\n\n";
    out << "  1. Los items son INDIVISIBLES (no se puede tomar una fraccion).\n";
    out << "  2. La propiedad de eleccion codiciosa NO se cumple: seleccionar\n";
    out << "     el item con mejor ratio puede impedir incluir una combinacion\n";
    out << "     de items con mayor valor total.\n";
    out << "  3. La subestructura optima SI se cumple, pero la eleccion local\n";
    out << "     optima no lleva a la solucion global optima.\n\n";

    // Simular solucion greedy para comparar
    std::vector<int> greedyOrder(items.size());
    std::iota(greedyOrder.begin(), greedyOrder.end(), 0);
    std::sort(greedyOrder.begin(), greedyOrder.end(), [&](int a, int b) {
        double ra = (items[a].weight > 0) ? static_cast<double>(items[a].value) / items[a].weight : 0;
        double rb = (items[b].weight > 0) ? static_cast<double>(items[b].value) / items[b].weight : 0;
        return ra > rb;
    });

    int greedyWeight = 0, greedyValue = 0;
    std::vector<int> greedySelected;
    for (int idx : greedyOrder) {
        if (greedyWeight + items[idx].weight <= W) {
            greedyWeight += items[idx].weight;
            greedyValue += items[idx].value;
            greedySelected.push_back(idx);
        }
    }

    out << "Comparacion empirica:\n";
    out << "  Solucion DP (optima):  valor=" << optimalValue << ", peso=" << totalWeight << "\n";
    out << "  Solucion Greedy:       valor=" << greedyValue << ", peso=" << greedyWeight << "\n";
    if (greedyValue < optimalValue) {
        out << "  Diferencia: " << (optimalValue - greedyValue) << " unidades de valor ("
            << std::fixed << std::setprecision(1)
            << (100.0 * (optimalValue - greedyValue) / optimalValue) << "% peor)\n";
    } else {
        out << "  En este caso particular, Greedy coincide con la solucion optima.\n";
    }

    out << "\n--- 4. Complejidad del Algoritmo ---\n\n";
    out << "Complejidad temporal: O(n * W) = O(" << items.size() << " * " << W
        << ") = O(" << items.size() * W << ")\n";
    out << "Complejidad espacial: O(n * W) = O(" << items.size() * W << ")\n\n";
    out << "NOTA SOBRE PSEUDOPOLINOMIALIDAD:\n";
    out << "  El algoritmo es pseudopolinomial porque W aparece como valor\n";
    out << "  numerico, no como tamano de entrada. El tamano real de la entrada\n";
    out << "  para W es log2(W) = " << std::fixed << std::setprecision(2) << std::log2(W) << " bits.\n";
    out << "  Si W = 2^k, la complejidad O(n * 2^k) es exponencial en k.\n";
    out << "  El problema de Mochila 0-1 es NP-completo, por lo que no se\n";
    out << "  espera un algoritmo polinomial verdadero (salvo P = NP).\n";

    out.close();
    std::cout << "\n  Resultados guardados en: " << outputPath << std::endl;
}
