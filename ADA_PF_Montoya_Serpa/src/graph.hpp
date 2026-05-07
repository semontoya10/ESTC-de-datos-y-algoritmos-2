// =============================================================================
// graph.hpp - Estructuras de Grafo y Union-Find
// Practica Final Integradora - ADA 2026/05
// =============================================================================
#ifndef GRAPH_HPP
#define GRAPH_HPP

#include "parser.hpp"
#include <vector>

struct GroupInfo {
    int groupId;
    int numCustomers;
    double avgMonthlyCharges;
    double avgTotalCharges;
    double avgTenure;
};

struct Edge {
    int u, v;
    double weight;
    bool operator<(const Edge& other) const { return weight < other.weight; }
};

class UnionFind {
public:
    UnionFind(int n);
    int find(int x);
    bool unite(int x, int y);
private:
    std::vector<int> parent;
    std::vector<int> rnk;
};

std::vector<GroupInfo> crearGrupos(const std::vector<Customer>& customers, int numGroups);
std::vector<Edge> construirGrafoCompleto(const std::vector<GroupInfo>& groups);

#endif // GRAPH_HPP
