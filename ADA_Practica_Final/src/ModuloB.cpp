// =============================================================================
// ModuloB.cpp - Implementacion del Algoritmo Codicioso (Kruskal)
// Grafo completo de 20 nodos + MST con Union-Find optimizado
// Practica Final Integradora - ADA 2026/01
// =============================================================================
#include "ModuloB.h"
#include "Timer.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <cmath>
#include <numeric>

// =============================================================================
// UNION-FIND con compresion de caminos y union por rango
// find: O(alpha(n)) amortizado ~ O(1)
// unite: O(alpha(n)) amortizado ~ O(1)
// =============================================================================
UnionFind::UnionFind(int n) : parent(n), rnk(n, 0) {
    // Inicialmente, cada nodo es su propio representante
    for (int i = 0; i < n; i++)
        parent[i] = i;
}

int UnionFind::find(int x) {
    // Compresion de caminos: cada nodo apunta directamente a la raiz
    if (parent[x] != x)
        parent[x] = find(parent[x]);
    return parent[x];
}

bool UnionFind::unite(int x, int y) {
    int rootX = find(x);
    int rootY = find(y);

    if (rootX == rootY) return false; // Ya estan en el mismo conjunto

    // Union por rango: el arbol mas bajo se une al mas alto
    if (rnk[rootX] < rnk[rootY]) {
        parent[rootX] = rootY;
    } else if (rnk[rootX] > rnk[rootY]) {
        parent[rootY] = rootX;
    } else {
        parent[rootY] = rootX;
        rnk[rootX]++;
    }
    return true;
}

// =============================================================================
// CREAR GRUPOS - Divide los clientes ordenados en numGroups grupos
// Los clientes ya vienen ordenados por tenure (desc) del Modulo A
// =============================================================================
std::vector<GroupInfo> ModuloB::crearGrupos(const std::vector<Customer>& customers, int numGroups) {
    std::vector<GroupInfo> groups(numGroups);
    int totalCustomers = customers.size();
    int baseSize = totalCustomers / numGroups;
    int remainder = totalCustomers % numGroups;

    int startIdx = 0;
    for (int g = 0; g < numGroups; g++) {
        int groupSize = baseSize + (g < remainder ? 1 : 0);

        double sumMonthly = 0.0, sumTotal = 0.0, sumTenure = 0.0;
        for (int i = startIdx; i < startIdx + groupSize; i++) {
            sumMonthly += customers[i].monthlyCharges;
            sumTotal += customers[i].totalCharges;
            sumTenure += customers[i].tenure;
        }

        groups[g].groupId = g;
        groups[g].numCustomers = groupSize;
        groups[g].avgMonthlyCharges = sumMonthly / groupSize;
        groups[g].avgTotalCharges = sumTotal / groupSize;
        groups[g].avgTenure = sumTenure / groupSize;

        startIdx += groupSize;
    }

    return groups;
}

// =============================================================================
// CONSTRUIR GRAFO COMPLETO - 20 nodos => C(20,2) = 190 aristas
// Peso de arista (i,j) = |avgMonthlyCharges_i - avgMonthlyCharges_j|
// Representa el costo de comunicacion entre dos agrupaciones
// =============================================================================
std::vector<Edge> ModuloB::construirGrafoCompleto(const std::vector<GroupInfo>& groups) {
    std::vector<Edge> edges;
    int n = groups.size();

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            Edge e;
            e.u = i;
            e.v = j;
            // Costo = diferencia absoluta de cargos mensuales promedio
            e.weight = std::abs(groups[i].avgMonthlyCharges - groups[j].avgMonthlyCharges);
            edges.push_back(e);
        }
    }

    return edges;
}

// =============================================================================
// KRUSKAL MST - Arbol de Expansion Minimo
// Complejidad: O(E log E) por el ordenamiento de aristas
// Propiedad: La eleccion codiciosa es segura por el Lema del Corte
// =============================================================================
std::vector<Edge> ModuloB::kruskalMST(std::vector<Edge>& edges, int numNodes) {
    std::vector<Edge> mst;

    // 1. Ordenar aristas por peso ascendente
    std::sort(edges.begin(), edges.end());

    // 2. Inicializar Union-Find
    UnionFind uf(numNodes);

    // 3. Iterar por aristas en orden de peso
    for (const Edge& e : edges) {
        if (mst.size() == static_cast<size_t>(numNodes - 1)) break;

        // Si los nodos no estan en el mismo componente, agregar la arista
        if (uf.unite(e.u, e.v)) {
            mst.push_back(e);
        }
    }

    return mst;
}

// =============================================================================
// EJECUTAR - Pipeline del Modulo B
// =============================================================================
std::vector<GroupInfo> ModuloB::ejecutar(const std::vector<Customer>& customers,
                                          const std::string& outputPath) {
    std::ofstream out(outputPath);
    const int NUM_GROUPS = 20;

    std::cout << "\n========================================================" << std::endl;
    std::cout << "  MODULO B: Red de Minimo Costo" << std::endl;
    std::cout << "  Paradigma: Algoritmo Codicioso (Kruskal)" << std::endl;
    std::cout << "========================================================\n" << std::endl;

    out << "========================================================\n";
    out << "  MODULO B: Red de Minimo Costo\n";
    out << "  Paradigma: Algoritmo Codicioso (Kruskal)\n";
    out << "  Union-Find con union por rango + compresion de caminos\n";
    out << "========================================================\n\n";

    // =========================================================================
    // PARTE 1: Crear 20 grupos de clientes
    // =========================================================================
    std::cout << "  1. Creando " << NUM_GROUPS << " agrupaciones de clientes..." << std::endl;
    auto groups = crearGrupos(customers, NUM_GROUPS);

    out << "--- 1. Agrupaciones de Clientes (20 nodos) ---\n\n";
    out << std::left << std::setw(8) << "Grupo"
        << std::setw(12) << "Clientes"
        << std::setw(14) << "AvgTenure"
        << std::setw(18) << "AvgMonthly($)"
        << std::setw(18) << "AvgTotal($)" << "\n";
    out << std::string(70, '-') << "\n";

    for (const auto& g : groups) {
        out << std::left << std::setw(8) << ("G" + std::to_string(g.groupId))
            << std::setw(12) << g.numCustomers
            << std::setw(14) << std::fixed << std::setprecision(2) << g.avgTenure
            << std::setw(18) << g.avgMonthlyCharges
            << std::setw(18) << g.avgTotalCharges << "\n";

        std::cout << "     G" << std::setw(2) << g.groupId
                  << ": " << std::setw(4) << g.numCustomers << " clientes"
                  << ", avgTenure=" << std::fixed << std::setprecision(1) << g.avgTenure
                  << ", avgMonthly=$" << std::setprecision(2) << g.avgMonthlyCharges << std::endl;
    }

    // =========================================================================
    // PARTE 2: Construir grafo completo
    // =========================================================================
    std::cout << "\n  2. Construyendo grafo completo..." << std::endl;
    auto edges = construirGrafoCompleto(groups);
    std::cout << "     Nodos: " << NUM_GROUPS << ", Aristas: " << edges.size() << std::endl;

    out << "\n--- 2. Grafo Completo ---\n\n";
    out << "Nodos: " << NUM_GROUPS << "\n";
    out << "Aristas: " << edges.size() << " (C(" << NUM_GROUPS << ",2) = "
        << NUM_GROUPS * (NUM_GROUPS - 1) / 2 << ")\n";
    out << "Peso de arista(i,j) = |avgMonthlyCharges_i - avgMonthlyCharges_j|\n\n";

    // Mostrar primeras 15 aristas ordenadas
    auto edgesCopy = edges;
    std::sort(edgesCopy.begin(), edgesCopy.end());
    out << "Primeras 15 aristas (por peso ascendente):\n";
    for (int i = 0; i < std::min(15, static_cast<int>(edgesCopy.size())); i++) {
        out << "  G" << edgesCopy[i].u << " -- G" << edgesCopy[i].v
            << "  peso=" << std::fixed << std::setprecision(4) << edgesCopy[i].weight << "\n";
    }

    // =========================================================================
    // PARTE 3: Aplicar Kruskal
    // =========================================================================
    std::cout << "\n  3. Ejecutando algoritmo de Kruskal..." << std::endl;

    Timer tKruskal;
    auto mst = kruskalMST(edges, NUM_GROUPS);
    double kruskalTime = tKruskal.elapsed();

    double totalCost = 0.0;
    for (const auto& e : mst) {
        totalCost += e.weight;
    }

    std::cout << "     Aristas en MST: " << mst.size() << " (esperado: " << NUM_GROUPS - 1 << ")" << std::endl;
    std::cout << "     Costo total del MST: $" << std::fixed << std::setprecision(4) << totalCost << std::endl;
    std::cout << "     Tiempo de Kruskal: " << std::fixed << std::setprecision(4) << kruskalTime << " ms" << std::endl;

    out << "\n--- 3. Arbol de Expansion Minimo (MST - Kruskal) ---\n\n";
    out << "Justificacion: La propiedad de eleccion codiciosa es segura\n";
    out << "por el Lema del Corte: para cualquier corte del grafo, la arista\n";
    out << "de menor peso que cruza el corte pertenece a algun MST.\n\n";

    out << std::left << std::setw(6) << "#"
        << std::setw(15) << "Arista"
        << std::setw(18) << "Peso (costo)" << "\n";
    out << std::string(39, '-') << "\n";

    for (size_t i = 0; i < mst.size(); i++) {
        out << std::left << std::setw(6) << (i + 1)
            << "G" << std::setw(2) << mst[i].u << " -- G" << std::setw(8) << mst[i].v
            << std::setw(18) << std::fixed << std::setprecision(4) << mst[i].weight << "\n";
    }

    out << std::string(39, '-') << "\n";
    out << "Aristas totales en MST: " << mst.size() << " (V-1 = " << NUM_GROUPS - 1 << ")\n";
    out << "Costo total del MST: $" << std::fixed << std::setprecision(4) << totalCost << "\n";
    out << "Tiempo de ejecucion: " << std::fixed << std::setprecision(4) << kruskalTime << " ms\n";

    // Complejidad
    int E = edges.size();
    int V = NUM_GROUPS;
    out << "\nComplejidad:\n";
    out << "  Ordenar aristas: O(E log E) = O(" << E << " * log(" << E << ")) = O("
        << static_cast<int>(E * std::log2(E)) << ")\n";
    out << "  Union-Find (E ops): O(E * alpha(V)) ~ O(" << E << ")\n";
    out << "  Total: O(E log E) = O(" << E << " log " << E << ")\n";

    out.close();
    std::cout << "\n  Resultados guardados en: " << outputPath << std::endl;

    return groups;
}
