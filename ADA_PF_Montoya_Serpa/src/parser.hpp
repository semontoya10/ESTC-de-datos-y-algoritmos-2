// =============================================================================
// parser.hpp - Lectura y parseo del CSV
// Practica Final Integradora - ADA 2026/05
// =============================================================================
#ifndef PARSER_HPP
#define PARSER_HPP

#include <string>
#include <vector>

// Estructura de datos del cliente (Telco Customer Churn)
struct Customer {
    std::string customerID;
    std::string gender;
    int seniorCitizen;
    std::string partner;
    std::string dependents;
    int tenure;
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
    double monthlyCharges;
    std::string totalCharges;
    std::string churn;
};

class Parser {
public:
    static std::vector<Customer> parse(const std::string& filename);

private:
    static std::vector<std::string> splitLine(const std::string& line);
    static std::string trim(const std::string& str);
};

#endif // PARSER_HPP
