// =============================================================================
// mergesort.cpp - Implementacion de MergeSort
// Practica Final Integradora - ADA 2026/05
// =============================================================================
#include "mergesort.hpp"

void merge(std::vector<Customer>& customers, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    std::vector<Customer> L(n1), R(n2);

    for (int i = 0; i < n1; i++) L[i] = customers[left + i];
    for (int j = 0; j < n2; j++) R[j] = customers[mid + 1 + j];

    int i = 0, j = 0, k = left;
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
    while (i < n1) { customers[k++] = L[i++]; }
    while (j < n2) { customers[k++] = R[j++]; }
}

void mergeSort(std::vector<Customer>& customers, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(customers, left, mid);
        mergeSort(customers, mid + 1, right);
        merge(customers, left, mid, right);
    }
}
