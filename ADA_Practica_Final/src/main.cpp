// =============================================================================
// main.cpp - Pipeline Principal
// Practica Final Integradora - Analisis y Diseno de Algoritmos (ADA)
// Universidad EAFIT - 2026/01
//
// Autores: Montoya & Serpa
//
// Este programa implementa un pipeline de tres modulos:
//   A) Divide y Venceras: MergeSort + Busqueda Binaria
//   B) Algoritmo Codicioso: Kruskal MST con Union-Find
//   C) Programacion Dinamica: Mochila 0-1
//
// Compilar: g++ -std=c++17 -O2 -Wall -o practica_final src/*.cpp
// Ejecutar: ./practica_final
// =============================================================================

#include <iostream>
#include <string>
#include <filesystem>
#include "CSVParser.h"
#include "ModuloA.h"
#include "ModuloB.h"
#include "ModuloC.h"
#include "Timer.h"

namespace fs = std::filesystem;

void printBanner() {
    std::cout << R"(
  ================================================================
   _____  _____            _____ _______ _____ _____          
  |  __ \|  __ \     /\   / ____|__   __|_   _/ ____|  /\    
  | |__) | |__) |   /  \ | |       | |    | || |      /  \   
  |  ___/|  _  /   / /\ \| |       | |    | || |     / /\ \  
  | |    | | \ \  / ____ \ |____   | |   _| || |____/ ____ \ 
  |_|    |_|  \_\/_/    \_\_____|  |_|  |_____\_____/_/    \_\
                                                               
   Analisis y Diseno de Algoritmos - Practica Final Integradora
   Universidad EAFIT - 2026/01
   Autores: Montoya & Serpa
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

    // Rutas de archivos
    std::string dataPath = "data/WA_Fn-UseC_-Telco-Customer-Churn.csv";
    std::string resultsDir = "results/";

    // Crear directorio de resultados si no existe
    fs::create_directories(resultsDir);

    // =========================================================================
    // CARGAR DATOS
    // =========================================================================
    std::cout << "  Cargando dataset desde: " << dataPath << std::endl;
    std::cout << "  --------------------------------------------------------" << std::endl;

    auto customers = CSVParser::parse(dataPath);

    if (customers.empty()) {
        std::cerr << "\n  No se pudieron cargar datos. Verifique el archivo CSV." << std::endl;
        return 1;
    }

    std::cout << "  --------------------------------------------------------\n" << std::endl;

    // Variables para almacenar resultados intermedios del pipeline
    std::vector<GroupInfo> groups;
    bool moduloADone = false;
    bool moduloBDone = false;

    int option;
    do {
        printMenu();
        std::cin >> option;

        switch (option) {
        case 1: {
            // ======= PIPELINE COMPLETO =======
            std::cout << "\n  >> Ejecutando Pipeline Completo <<\n" << std::endl;
            Timer tTotal;

            // Copia de los datos para no afectar las ejecuciones individuales
            auto customersCopy = customers;

            // Modulo A
            ModuloA::ejecutar(customersCopy, resultsDir + "solicitudes_ordenadas.csv", resultsDir + "busquedas_A.txt");
            moduloADone = true;

            // Modulo B (usa datos ordenados del Modulo A)
            groups = ModuloB::ejecutar(customersCopy, resultsDir + "mst_red.txt");
            moduloBDone = true;

            // Modulo C (usa grupos del Modulo B)
            ModuloC::ejecutar(groups, resultsDir + "asignacion_bw.txt");

            std::cout << "\n========================================================" << std::endl;
            std::cout << "  PIPELINE COMPLETO FINALIZADO" << std::endl;
            std::cout << "  Tiempo total: " << std::fixed << std::setprecision(2)
                      << tTotal.elapsed() << " ms" << std::endl;
            std::cout << "========================================================" << std::endl;
            std::cout << "\n  Archivos generados en " << resultsDir << ":" << std::endl;
            std::cout << "    - solicitudes_ordenadas.csv" << std::endl;
            std::cout << "    - busquedas_A.txt" << std::endl;
            std::cout << "    - mst_red.txt" << std::endl;
            std::cout << "    - asignacion_bw.txt" << std::endl;
            break;
        }
        case 2: {
            // ======= MODULO A =======
            auto customersCopy = customers;
            ModuloA::ejecutar(customersCopy, resultsDir + "solicitudes_ordenadas.csv", resultsDir + "busquedas_A.txt");
            customers = customersCopy; // Actualizar con datos ordenados
            moduloADone = true;
            break;
        }
        case 3: {
            // ======= MODULO B =======
            if (!moduloADone) {
                std::cout << "\n  [INFO] Ejecutando Modulo A primero (prerequisito)..." << std::endl;
                ModuloA::ejecutar(customers, resultsDir + "solicitudes_ordenadas.csv", resultsDir + "busquedas_A.txt");
                moduloADone = true;
            }
            groups = ModuloB::ejecutar(customers, resultsDir + "mst_red.txt");
            moduloBDone = true;
            break;
        }
        case 4: {
            // ======= MODULO C =======
            if (!moduloADone) {
                std::cout << "\n  [INFO] Ejecutando Modulo A primero (prerequisito)..." << std::endl;
                ModuloA::ejecutar(customers, resultsDir + "solicitudes_ordenadas.csv", resultsDir + "busquedas_A.txt");
                moduloADone = true;
            }
            if (!moduloBDone) {
                std::cout << "\n  [INFO] Ejecutando Modulo B primero (prerequisito)..." << std::endl;
                groups = ModuloB::ejecutar(customers, resultsDir + "mst_red.txt");
                moduloBDone = true;
            }
            ModuloC::ejecutar(groups, resultsDir + "asignacion_bw.txt");
            break;
        }
        case 0:
            std::cout << "\n  Hasta luego!\n" << std::endl;
            break;
        default:
            std::cout << "\n  Opcion invalida. Intente de nuevo." << std::endl;
        }
    } while (option != 0);

    return 0;
}
