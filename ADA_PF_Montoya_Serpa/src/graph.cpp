// =============================================================================
// graph.cpp - Implementacion de estructuras de Grafo
// Practica Final Integradora - ADA 2026/05
// =============================================================================
#include "graph.hpp"
#include <cmath>
#include <numeric>

UnionFind::UnionFind(int n) : parent(n), rnk(n, 0) {
    for (int i = 0; i < n; i++) parent[i] = i;
}

int UnionFind::find(int x) {
    if (parent[x] != x) parent[x] = find(parent[x]);
    return parent[x];
}

bool UnionFind::unite(int x, int y) {
    int rootX = find(x);
    int rootY = find(y);
    if (rootX == rootY) return false;
    if (rnk[rootX] < rnk[rootY]) parent[rootX] = rootY;
    else if (rnk[rootX] > rnk[rootY]) parent[rootY] = rootX;
    else { parent[rootY] = rootX; rnk[rootX]++; }
    return true;
}

std::vector<GroupInfo> crearGrupos(const std::vector<Customer>& customers, int numGroups) {
    std::vector<GroupInfo> groups(numGroups);
    int total = customers.size();
    int baseSize = total / numGroups;
    int remainder = total % numGroups;
    int startIdx = 0;

    for (int g = 0; g < numGroups; g++) {
        int groupSize = baseSize + (g < remainder ? 1 : 0);
        double sumM = 0, sumT = 0, sumTen = 0;
        for (int i = startIdx; i < startIdx + groupSize; i++) {
            sumM += customers[i].monthlyCharges;
            sumT += std::stod(customers[i].totalCharges.empty() ? "0" : customers[i].totalCharges);
            sumTen += customers[i].tenure;
        }
        groups[g].groupId = g;
        groups[g].numCustomers = groupSize;
        groups[g].avgMonthlyCharges = sumM / groupSize;
        groups[g].avgTotalCharges = sumT / groupSize;
        groups[g].avgTenure = sumTen / groupSize;
        startIdx += groupSize;
    }
    return groups;
}

std::vector<Edge> construirGrafoCompleto(const std::vector<GroupInfo>& groups) {
    std::vector<Edge> edges;
    int n = groups.size();
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            edges.push_back({i, j, std::abs(groups[i].avgMonthlyCharges - groups[j].avgMonthlyCharges)});
        }
    }
    return edges;
}
