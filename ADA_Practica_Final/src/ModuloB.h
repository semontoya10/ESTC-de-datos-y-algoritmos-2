// =============================================================================
// ModuloB.h - Algoritmo Codicioso: Kruskal con Union-Find
// Practica Final Integradora - ADA 2026/01
// =============================================================================
#ifndef MODULOB_H
#define MODULOB_H

#include <vector>
#include <string>
#include "Customer.h"

// Estructura para representar una arista del grafo
struct Edge {
    int u, v;           // Nodos que conecta
    double weight;      // Peso (costo) de la arista

    bool operator<(const Edge& other) const {
        return weight < other.weight;
    }
};

// Informacion resumida de cada grupo de clientes
struct GroupInfo {
    int groupId;
    int numCustomers;
    double avgMonthlyCharges;
    double avgTotalCharges;
    double avgTenure;
};

// Estructura de datos Union-Find con optimizaciones
class UnionFind {
private:
    std::vector<int> parent;
    std::vector<int> rnk; // rank

public:
    UnionFind(int n);
    int find(int x);        // Con compresion de caminos
    bool unite(int x, int y); // Con union por rango
};

class ModuloB {
public:
    // Ejecuta el modulo y retorna la info de los grupos para el Modulo C
    static std::vector<GroupInfo> ejecutar(const std::vector<Customer>& customers,
                                           const std::string& outputPath);

private:
    // Divide los clientes (ya ordenados) en numGroups grupos
    static std::vector<GroupInfo> crearGrupos(const std::vector<Customer>& customers, int numGroups);
    // Construye un grafo completo a partir de los grupos
    static std::vector<Edge> construirGrafoCompleto(const std::vector<GroupInfo>& groups);
    // Algoritmo de Kruskal para encontrar el MST
    static std::vector<Edge> kruskalMST(std::vector<Edge>& edges, int numNodes);
};

#endif // MODULOB_H
