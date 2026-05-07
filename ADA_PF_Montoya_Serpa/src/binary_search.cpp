// =============================================================================
// binary_search.cpp - Implementacion de Busqueda Binaria
// Practica Final Integradora - ADA 2026/05
// =============================================================================
#include "binary_search.hpp"

int binarySearchDesc(const std::vector<Customer>& customers, int left, int right, int targetTenure) {
    if (left > right) return -1;
    int mid = left + (right - left) / 2;

    if (customers[mid].tenure == targetTenure) {
        while (mid > left && customers[mid - 1].tenure == targetTenure) mid--;
        return mid;
    }

    if (customers[mid].tenure > targetTenure) {
        return binarySearchDesc(customers, mid + 1, right, targetTenure);
    } else {
        return binarySearchDesc(customers, left, mid - 1, targetTenure);
    }
}
