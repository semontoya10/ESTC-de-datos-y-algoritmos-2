// =============================================================================
// main.cpp - Orquestador del Pipeline Completo
// Practica Final Integradora - ADA 2026/05
// =============================================================================
#include "parser.hpp"
#include "mergesort.hpp"
#include "binary_search.hpp"
#include "graph.hpp"
#include "kruskal.hpp"
#include "knapsack.hpp"
#include "timer.hpp"
#include <filesystem>
#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
#include <cmath>
#include <algorithm>

namespace fs = std::filesystem;

// Funciones auxiliares para reportes (manteniendo la logica original de los modulos)
void ejecutarModuloA(std::vector<Customer>& customers, const std::string& outOrdenadas, const std::string& outBusquedas);
std::vector<GroupInfo> ejecutarModuloB(const std::vector<Customer>& customers, const std::string& outMST);
void ejecutarModuloC(const std::vector<GroupInfo>& groups, const std::string& outBW);

void printBanner() {
    std::cout << R"(
  ================================================================         
   Analisis y Diseno de Algoritmos - Practica Final Integradora
   Universidad EAFIT - 2026/05
   Autor: Sebastian Montoya Serpa
  ================================================================
    )" << std::endl;
}

void printMenu() {
    std::cout << "\n  ==================== MENU ====================" << std::endl;
    std::cout << "  1. Ejecutar Pipeline Completo (A -> B -> C)" << std::endl;
    std::cout << "  2. Modulo A: Divide y Venceras (MergeSort)" << std::endl;
    std::cout << "  3. Modulo B: Codicioso (Kruskal MST)" << std::endl;
    std::cout << "  4. Modulo C: Prog. Dinamica (Mochila 0-1)" << std::endl;
    std::cout << "  0. Salir" << std::endl;
    std::cout << "  ===============================================" << std::endl;
    std::cout << "  Seleccione una opcion: ";
}

int main() {
    printBanner();

    std::string dataPath = "data/WA_Fn-UseC_-Telco-Customer-Churn.csv";
    std::string resultsDir = "results/";
    fs::create_directories(resultsDir);

    std::cout << "  Cargando dataset desde: " << dataPath << std::endl;
    auto customers = Parser::parse(dataPath);

    if (customers.empty()) {
        std::cerr << "  Error al cargar datos." << std::endl;
        return 1;
    }

    std::vector<GroupInfo> groups;
    bool moduloADone = false, moduloBDone = false;
    int option;

    do {
        printMenu();
        if (!(std::cin >> option)) break;

        switch (option) {
            case 1: {
                Timer tTotal;
                auto customersCopy = customers;
                ejecutarModuloA(customersCopy, resultsDir + "solicitudes_ordenadas.csv", resultsDir + "busquedas_A.txt");
                moduloADone = true;
                groups = ejecutarModuloB(customersCopy, resultsDir + "mst_red.txt");
                moduloBDone = true;
                ejecutarModuloC(groups, resultsDir + "asignacion_bw.txt");
                std::cout << "\n  PIPELINE FINALIZADO en " << tTotal.elapsed() << " ms" << std::endl;
                break;
            }
            case 2:
                ejecutarModuloA(customers, resultsDir + "solicitudes_ordenadas.csv", resultsDir + "busquedas_A.txt");
                moduloADone = true;
                break;
            case 3:
                if (!moduloADone) {
                    ejecutarModuloA(customers, resultsDir + "solicitudes_ordenadas.csv", resultsDir + "busquedas_A.txt");
                    moduloADone = true;
                }
                groups = ejecutarModuloB(customers, resultsDir + "mst_red.txt");
                moduloBDone = true;
                break;
            case 4:
                if (!moduloADone) {
                    ejecutarModuloA(customers, resultsDir + "solicitudes_ordenadas.csv", resultsDir + "busquedas_A.txt");
                    moduloADone = true;
                }
                if (!moduloBDone) {
                    groups = ejecutarModuloB(customers, resultsDir + "mst_red.txt");
                    moduloBDone = true;
                }
                ejecutarModuloC(groups, resultsDir + "asignacion_bw.txt");
                break;
            case 0: break;
            default: std::cout << "Opcion invalida." << std::endl;
        }
    } while (option != 0);

    return 0;
}

// IMPLEMENTACION DE LOGICA DE REPORTES (Mantenida del diseño original pero refactorizada)

void ejecutarModuloA(std::vector<Customer>& customers, const std::string& outOrdenadas, const std::string& outBusquedas) {
    std::ofstream out(outBusquedas);
    std::ofstream csvOut(outOrdenadas);
    std::cout << "\n--- Ejecutando Modulo A (Divide y Venceras) ---" << std::endl;

    // Analisis empirico
    std::vector<int> sizes = {1000, 3500, (int)customers.size()};
    for (int n : sizes) {
        std::vector<Customer> sample(customers.begin(), customers.begin() + n);
        Timer t;
        mergeSort(sample, 0, n - 1);
        std::cout << "  n=" << n << " -> " << t.elapsed() << " ms" << std::endl;
    }

    mergeSort(customers, 0, customers.size() - 1);
    
    // Guardar CSV ordenado
    csvOut << "customerID,gender,SeniorCitizen,Partner,Dependents,tenure,PhoneService,MultipleLines,InternetService,OnlineSecurity,OnlineBackup,DeviceProtection,TechSupport,StreamingTV,StreamingMovies,Contract,PaperlessBilling,PaymentMethod,MonthlyCharges,TotalCharges,Churn\n";
    for (const auto& c : customers) {
        csvOut << c.customerID << "," << c.gender << "," << c.seniorCitizen << "," << c.partner << "," << c.dependents << "," << c.tenure << "," << c.phoneService << "," << c.multipleLines << "," << c.internetService << "," << c.onlineSecurity << "," << c.onlineBackup << "," << c.deviceProtection << "," << c.techSupport << "," << c.streamingTV << "," << c.streamingMovies << "," << c.contract << "," << c.paperlessBilling << "," << c.paymentMethod << "," << c.monthlyCharges << "," << c.totalCharges << "," << c.churn << "\n";
    }

    // Busquedas
    std::vector<int> searchV = {72, 48, 36, 12, 1, 0};
    for (int k : searchV) {
        Timer ts;
        int idx = binarySearchDesc(customers, 0, customers.size() - 1, k);
        out << "Tenure " << k << " encontrado en indice: " << idx << " (Tiempo: " << ts.elapsed() << " ms)\n";
    }
}

std::vector<GroupInfo> ejecutarModuloB(const std::vector<Customer>& customers, const std::string& outMST) {
    std::ofstream out(outMST);
    std::cout << "\n--- Ejecutando Modulo B (Codicioso - Kruskal) ---" << std::endl;
    auto groups = crearGrupos(customers, 20);
    auto edges = construirGrafoCompleto(groups);
    Timer t;
    auto mst = kruskalMST(edges, 20);
    std::cout << "  MST completado en " << t.elapsed() << " ms" << std::endl;

    double cost = 0;
    for (const auto& e : mst) {
        cost += e.weight;
        out << "G" << e.u << " - G" << e.v << " cost: " << e.weight << "\n";
    }
    out << "Total MST Cost: " << cost << "\n";
    return groups;
}

void ejecutarModuloC(const std::vector<GroupInfo>& groups, const std::string& outBW) {
    std::ofstream out(outBW);
    std::cout << "\n--- Ejecutando Modulo C (Prog. Dinamica - Mochila) ---" << std::endl;
    auto items = crearItems(groups);
    Timer t;
    auto [val, selected] = knapsackDP(items, 500);
    std::cout << "  Mochila completada en " << t.elapsed() << " ms. Valor: " << val << std::endl;

    out << "Valor optimo: " << val << "\nItems seleccionados:\n";
    for (int i : selected) out << items[i].label << " (w:" << items[i].weight << ", v:" << items[i].value << ")\n";
}
