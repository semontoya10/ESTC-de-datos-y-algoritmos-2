// =============================================================================
// kruskal.cpp - Implementacion del Algoritmo de Kruskal
// Practica Final Integradora - ADA 2026/05
// =============================================================================
#include "kruskal.hpp"
#include <algorithm>

std::vector<Edge> kruskalMST(std::vector<Edge>& edges, int numNodes) {
    std::vector<Edge> mst;
    std::sort(edges.begin(), edges.end());
    UnionFind uf(numNodes);
    for (const Edge& e : edges) {
        if (mst.size() == static_cast<size_t>(numNodes - 1)) break;
        if (uf.unite(e.u, e.v)) {
            mst.push_back(e);
        }
    }
    return mst;
}
