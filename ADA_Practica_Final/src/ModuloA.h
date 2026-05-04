// =============================================================================
// ModuloA.h - Divide y Venceras: MergeSort + Busqueda Binaria Recursiva
// Practica Final Integradora - ADA 2026/01
// =============================================================================
#ifndef MODULOA_H
#define MODULOA_H

#include <vector>
#include <string>
#include "Customer.h"

class ModuloA {
public:
    // MergeSort descendente por tenure - O(n log n) estable
    static void mergeSort(std::vector<Customer>& customers, int left, int right);

    // Busqueda binaria recursiva por tenure (arreglo descendente)
    // Retorna el indice de la primera ocurrencia o -1 si no se encuentra
    static int binarySearchDesc(const std::vector<Customer>& customers,
                                int left, int right, int targetTenure);

    // Ejecutar modulo completo con mediciones empiricas
    static void ejecutar(std::vector<Customer>& customers, const std::string& outOrdenadas, const std::string& outBusquedas);

private:
    static void merge(std::vector<Customer>& customers, int left, int mid, int right);
};

#endif // MODULOA_H
