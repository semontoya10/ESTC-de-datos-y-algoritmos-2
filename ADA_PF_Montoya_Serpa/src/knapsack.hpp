// =============================================================================
// knapsack.hpp - Programacion Dinamica: Mochila 0-1
// Practica Final Integradora - ADA 2026/05
// =============================================================================
#ifndef KNAPSACK_HPP
#define KNAPSACK_HPP

#include "graph.hpp"
#include <vector>
#include <string>

struct KnapsackItem {
    int id;
    int weight;
    int value;
    std::string label;
};

std::vector<KnapsackItem> crearItems(const std::vector<GroupInfo>& groups);
std::pair<int, std::vector<int>> knapsackDP(const std::vector<KnapsackItem>& items, int W);

#endif // KNAPSACK_HPP
