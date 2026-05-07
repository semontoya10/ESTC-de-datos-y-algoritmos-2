// =============================================================================
// mergesort.hpp - MergeSort O(n log n) estable
// Practica Final Integradora - ADA 2026/05
// =============================================================================
#ifndef MERGESORT_HPP
#define MERGESORT_HPP

#include "parser.hpp"
#include <vector>

void mergeSort(std::vector<Customer>& customers, int left, int right);
void merge(std::vector<Customer>& customers, int left, int mid, int right);

#endif // MERGESORT_HPP
