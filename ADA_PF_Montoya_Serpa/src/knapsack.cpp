// =============================================================================
// knapsack.cpp - Implementacion de Mochila 0-1
// Practica Final Integradora - ADA 2026/05
// =============================================================================
#include "knapsack.hpp"
#include <cmath>
#include <algorithm>

std::vector<KnapsackItem> crearItems(const std::vector<GroupInfo>& groups) {
    std::vector<KnapsackItem> items;
    for (const auto& g : groups) {
        KnapsackItem item;
        item.id = g.groupId;
        item.weight = static_cast<int>(std::round(g.avgTotalCharges));
        item.value = static_cast<int>(std::round(g.avgMonthlyCharges * 10));
        item.label = "G" + std::to_string(g.groupId) + " (tenure~" + std::to_string(static_cast<int>(std::round(g.avgTenure))) + ")";
        items.push_back(item);
    }
    return items;
}

std::pair<int, std::vector<int>> knapsackDP(const std::vector<KnapsackItem>& items, int W) {
    int n = items.size();
    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(W + 1, 0));
    for (int i = 1; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            dp[i][w] = dp[i-1][w];
            if (items[i-1].weight <= w) {
                dp[i][w] = std::max(dp[i][w], dp[i-1][w - items[i-1].weight] + items[i-1].value);
            }
        }
    }
    std::vector<int> selected;
    int w = W;
    for (int i = n; i > 0; i--) {
        if (dp[i][w] != dp[i-1][w]) {
            selected.push_back(i - 1);
            w -= items[i-1].weight;
        }
    }
    std::reverse(selected.begin(), selected.end());
    return {dp[n][W], selected};
}
