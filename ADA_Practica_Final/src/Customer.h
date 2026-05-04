// =============================================================================
// Customer.h - Estructura de datos para representar un cliente de Telco
// Practica Final Integradora - ADA 2026/01
// =============================================================================
#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <string>

struct Customer {
    std::string customerID;
    std::string gender;
    int seniorCitizen;
    std::string partner;
    std::string dependents;
    int tenure;                 // Antiguedad en meses
    std::string phoneService;
    std::string multipleLines;
    std::string internetService;
    std::string onlineSecurity;
    std::string onlineBackup;
    std::string deviceProtection;
    std::string techSupport;
    std::string streamingTV;
    std::string streamingMovies;
    std::string contract;
    std::string paperlessBilling;
    std::string paymentMethod;
    double monthlyCharges;      // Cargos mensuales
    double totalCharges;        // Cargos totales acumulados
    std::string churn;          // Si el cliente se fue ("Yes"/"No")
};

#endif // CUSTOMER_H
