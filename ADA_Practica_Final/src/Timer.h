// =============================================================================
// Timer.h - Utilidad para medir tiempos de ejecucion con alta precision
// Practica Final Integradora - ADA 2026/01
// =============================================================================
#ifndef TIMER_H
#define TIMER_H

#include <chrono>
#include <string>
#include <iostream>
#include <iomanip>

class Timer {
private:
    std::chrono::high_resolution_clock::time_point start;
    std::string label;

public:
    Timer(const std::string& lbl = "") : label(lbl) {
        start = std::chrono::high_resolution_clock::now();
    }

    // Retorna el tiempo transcurrido en milisegundos
    double elapsed() const {
        auto end = std::chrono::high_resolution_clock::now();
        return std::chrono::duration<double, std::milli>(end - start).count();
    }

    void reset() {
        start = std::chrono::high_resolution_clock::now();
    }

    void report() const {
        std::cout << "  [" << label << "] Tiempo: "
                  << std::fixed << std::setprecision(4) << elapsed() << " ms" << std::endl;
    }
};

#endif // TIMER_H
