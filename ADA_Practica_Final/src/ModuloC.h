// =============================================================================
// ModuloC.h - Programacion Dinamica: Mochila 0-1 (Knapsack)
// Practica Final Integradora - ADA 2026/01
// =============================================================================
#ifndef MODULOC_H
#define MODULOC_H

#include <vector>
#include <string>
#include "ModuloB.h"

// Item para el problema de la mochila
struct KnapsackItem {
    int id;             // ID del grupo
    int weight;         // round(avgTotalCharges)
    int value;          // round(avgMonthlyCharges * 10)
    std::string label;  // Etiqueta descriptiva del grupo
};

class ModuloC {
public:
    // Ejecuta el modulo de Mochila 0-1
    static void ejecutar(const std::vector<GroupInfo>& groups,
                         const std::string& outputPath);

private:
    // Crea los items a partir de los grupos
    static std::vector<KnapsackItem> crearItems(const std::vector<GroupInfo>& groups);
    // DP tabulacion + backtracking. Retorna (valorOptimo, indicesSeleccionados)
    static std::pair<int, std::vector<int>> knapsackDP(const std::vector<KnapsackItem>& items, int W);
};

#endif // MODULOC_H
