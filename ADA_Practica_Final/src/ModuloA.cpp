// =============================================================================
// ModuloA.cpp - Implementacion de Divide y Venceras
// MergeSort O(n log n) estable + Busqueda Binaria Recursiva O(log n)
// Practica Final Integradora - ADA 2026/01
// =============================================================================
#include "ModuloA.h"
#include "Timer.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <cmath>

// =============================================================================
// MERGE - Funcion auxiliar que combina dos subarreglos ordenados
// Complejidad: O(n) donde n = right - left + 1
// =============================================================================
void ModuloA::merge(std::vector<Customer>& customers, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    // Crear arreglos temporales
    std::vector<Customer> L(n1), R(n2);

    for (int i = 0; i < n1; i++)
        L[i] = customers[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = customers[mid + 1 + j];

    int i = 0, j = 0, k = left;

    // Mezcla descendente por tenure (>= garantiza estabilidad)
    while (i < n1 && j < n2) {
        if (L[i].tenure >= R[j].tenure) {
            customers[k] = L[i];
            i++;
        } else {
            customers[k] = R[j];
            j++;
        }
        k++;
    }

    // Copiar elementos restantes
    while (i < n1) { customers[k++] = L[i++]; }
    while (j < n2) { customers[k++] = R[j++]; }
}

// =============================================================================
// MERGESORT - Divide y Venceras recursivo
// T(n) = 2T(n/2) + O(n)  =>  O(n log n) por Teorema Maestro
// =============================================================================
void ModuloA::mergeSort(std::vector<Customer>& customers, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;   // Evita overflow
        mergeSort(customers, left, mid);        // Dividir izquierda
        mergeSort(customers, mid + 1, right);   // Dividir derecha
        merge(customers, left, mid, right);     // Conquistar (mezclar)
    }
}

// =============================================================================
// BUSQUEDA BINARIA RECURSIVA - Sobre arreglo ordenado descendente
// Complejidad: O(log n)
// Retorna indice de primera ocurrencia, o -1 si no existe
// =============================================================================
int ModuloA::binarySearchDesc(const std::vector<Customer>& customers,
                               int left, int right, int targetTenure) {
    // Caso base: no encontrado
    if (left > right) return -1;

    int mid = left + (right - left) / 2;

    if (customers[mid].tenure == targetTenure) {
        // Retroceder para encontrar la primera ocurrencia
        while (mid > left && customers[mid - 1].tenure == targetTenure) {
            mid--;
        }
        return mid;
    }

    // Arreglo descendente: si el medio es mayor, buscar a la derecha
    if (customers[mid].tenure > targetTenure) {
        return binarySearchDesc(customers, mid + 1, right, targetTenure);
    } else {
        return binarySearchDesc(customers, left, mid - 1, targetTenure);
    }
}

// =============================================================================
// EJECUTAR - Pipeline del Modulo A completo
// 1. Analisis empirico de tiempos para n = {1000, 3500, 7043}
// 2. Ordenamiento completo descendente por tenure
// 3. Busquedas binarias de ejemplo
// =============================================================================
void ModuloA::ejecutar(std::vector<Customer>& customers, const std::string& outOrdenadas, const std::string& outBusquedas) {
    std::ofstream out(outBusquedas);
    std::ofstream csvOut(outOrdenadas);

    std::cout << "\n========================================================" << std::endl;
    std::cout << "  MODULO A: Procesamiento de Solicitudes" << std::endl;
    std::cout << "  Paradigma: Divide y Venceras" << std::endl;
    std::cout << "========================================================\n" << std::endl;

    out << "========================================================\n";
    out << "  MODULO A: Procesamiento de Solicitudes\n";
    out << "  Paradigma: Divide y Venceras\n";
    out << "  Algoritmos: MergeSort + Busqueda Binaria Recursiva\n";
    out << "========================================================\n\n";

    // =========================================================================
    // PARTE 1: Analisis empirico de tiempos de MergeSort
    // =========================================================================
    std::vector<int> sizes = {1000, 3500, static_cast<int>(customers.size())};

    out << "--- 1. Analisis Empirico de Tiempos (MergeSort Descendente) ---\n\n";
    out << "Justificacion: MergeSort se elige por su estabilidad y complejidad\n";
    out << "garantizada O(n log n) en el peor caso (Teorema Maestro: T(n) = 2T(n/2) + O(n)).\n\n";

    out << std::left << std::setw(12) << "n"
        << std::setw(20) << "Tiempo (ms)"
        << std::setw(20) << "n*log2(n)" << "\n";
    out << std::string(52, '-') << "\n";

    std::cout << "  1. Analisis empirico de tiempos de MergeSort:" << std::endl;
    std::cout << std::left << "     " << std::setw(12) << "n"
              << std::setw(20) << "Tiempo (ms)"
              << std::setw(20) << "n*log2(n)" << std::endl;
    std::cout << "     " << std::string(52, '-') << std::endl;

    for (int n : sizes) {
        if (n > static_cast<int>(customers.size())) n = customers.size();

        // Copia para no alterar el original durante las mediciones
        std::vector<Customer> sample(customers.begin(), customers.begin() + n);

        Timer t;
        mergeSort(sample, 0, n - 1);
        double elapsed = t.elapsed();

        double nlogn = n * std::log2(n);

        std::cout << "     " << std::left << std::setw(12) << n
                  << std::setw(20) << std::fixed << std::setprecision(4) << elapsed
                  << std::setw(20) << std::fixed << std::setprecision(0) << nlogn << std::endl;
        out << std::left << std::setw(12) << n
            << std::setw(20) << std::fixed << std::setprecision(4) << elapsed
            << std::setw(20) << std::fixed << std::setprecision(0) << nlogn << "\n";
    }

    // =========================================================================
    // PARTE 2: Ordenar el arreglo completo
    // =========================================================================
    std::cout << "\n  2. Ordenando " << customers.size()
              << " registros por tenure (descendente)..." << std::endl;

    Timer tFull;
    mergeSort(customers, 0, customers.size() - 1);
    tFull.report();

    // Escribir CSV completo
    csvOut << "customerID,gender,SeniorCitizen,Partner,Dependents,tenure,PhoneService,MultipleLines,InternetService,OnlineSecurity,OnlineBackup,DeviceProtection,TechSupport,StreamingTV,StreamingMovies,Contract,PaperlessBilling,PaymentMethod,MonthlyCharges,TotalCharges,Churn\n";
    for (const auto& c : customers) {
        csvOut << c.customerID << "," << c.gender << "," << c.seniorCitizen << "," << c.partner << ","
               << c.dependents << "," << c.tenure << "," << c.phoneService << "," << c.multipleLines << ","
               << c.internetService << "," << c.onlineSecurity << "," << c.onlineBackup << ","
               << c.deviceProtection << "," << c.techSupport << "," << c.streamingTV << ","
               << c.streamingMovies << "," << c.contract << "," << c.paperlessBilling << ","
               << c.paymentMethod << "," << c.monthlyCharges << "," << c.totalCharges << "," << c.churn << "\n";
    }
    csvOut.close();

    // Verificar ordenamiento
    bool sorted = true;
    for (size_t i = 1; i < customers.size(); i++) {
        if (customers[i].tenure > customers[i-1].tenure) {
            sorted = false;
            break;
        }
    }
    std::cout << "     Verificacion: " << (sorted ? "CORRECTO" : "ERROR") << std::endl;

    out << "\n--- 2. Resultado del Ordenamiento ---\n\n";
    out << "Total registros ordenados: " << customers.size() << "\n";
    out << "Verificacion: " << (sorted ? "CORRECTO (descendente por tenure)" : "ERROR") << "\n\n";

    out << std::left << std::setw(6) << "#"
        << std::setw(15) << "CustomerID"
        << std::setw(10) << "Tenure"
        << std::setw(16) << "MonthlyChg($)"
        << std::setw(16) << "TotalChg($)"
        << std::setw(10) << "Churn" << "\n";
    out << std::string(73, '-') << "\n";

    // Mostrar primeros 20
    int showTop = std::min(20, static_cast<int>(customers.size()));
    for (int i = 0; i < showTop; i++) {
        out << std::left << std::setw(6) << (i + 1)
            << std::setw(15) << customers[i].customerID
            << std::setw(10) << customers[i].tenure
            << std::setw(16) << std::fixed << std::setprecision(2) << customers[i].monthlyCharges
            << std::setw(16) << customers[i].totalCharges
            << std::setw(10) << customers[i].churn << "\n";
    }
    out << "  ... (" << customers.size() - 30 << " registros intermedios) ...\n";

    // Mostrar ultimos 10
    int startIdx = std::max(showTop, static_cast<int>(customers.size()) - 10);
    for (int i = startIdx; i < static_cast<int>(customers.size()); i++) {
        out << std::left << std::setw(6) << (i + 1)
            << std::setw(15) << customers[i].customerID
            << std::setw(10) << customers[i].tenure
            << std::setw(16) << std::fixed << std::setprecision(2) << customers[i].monthlyCharges
            << std::setw(16) << customers[i].totalCharges
            << std::setw(10) << customers[i].churn << "\n";
    }

    // =========================================================================
    // PARTE 3: Busqueda Binaria Recursiva
    // =========================================================================
    std::vector<int> searchValues = {72, 48, 36, 12, 1, 0};

    out << "\n--- 3. Busqueda Binaria Recursiva por Tenure ---\n\n";
    std::cout << "\n  3. Busqueda binaria recursiva:" << std::endl;

    for (int k : searchValues) {
        Timer tSearch;
        int idx = binarySearchDesc(customers, 0, customers.size() - 1, k);
        double searchTime = tSearch.elapsed();

        if (idx != -1) {
            // Contar total de ocurrencias
            int count = 0;
            for (int i = idx; i < static_cast<int>(customers.size()) && customers[i].tenure == k; i++) {
                count++;
            }
            std::cout << "     tenure=" << std::left << std::setw(4) << k
                      << " -> indice " << std::setw(5) << idx
                      << " (" << count << " registros, "
                      << std::fixed << std::setprecision(4) << searchTime << " ms)" << std::endl;

            out << "  Busqueda tenure=" << k << ":\n";
            out << "    Encontrado en indice: " << idx << "\n";
            out << "    Total ocurrencias: " << count << "\n";
            out << "    Primer resultado: " << customers[idx].customerID
                << " (Monthly=$" << std::fixed << std::setprecision(2) << customers[idx].monthlyCharges
                << ", Total=$" << customers[idx].totalCharges << ")\n";
            out << "    Tiempo de busqueda: " << std::fixed << std::setprecision(4) << searchTime << " ms\n\n";
        } else {
            std::cout << "     tenure=" << std::left << std::setw(4) << k
                      << " -> No encontrado ("
                      << std::fixed << std::setprecision(4) << searchTime << " ms)" << std::endl;
            out << "  Busqueda tenure=" << k << ": No encontrado\n";
            out << "    Tiempo: " << std::fixed << std::setprecision(4) << searchTime << " ms\n\n";
        }
    }

    out.close();
    std::cout << "\n  Resultados guardados en: " << outOrdenadas << " y " << outBusquedas << std::endl;
}
