// =============================================================================
// CSVParser.h - Parser para el dataset Telco Customer Churn
// Practica Final Integradora - ADA 2026/01
// =============================================================================
#ifndef CSVPARSER_H
#define CSVPARSER_H

#include <vector>
#include <string>
#include "Customer.h"

class CSVParser {
public:
    // Parsea el archivo CSV y retorna un vector de clientes
    static std::vector<Customer> parse(const std::string& filename);

private:
    // Divide una linea CSV respetando campos entre comillas
    static std::vector<std::string> splitLine(const std::string& line);
    // Elimina espacios y comillas de los extremos
    static std::string trim(const std::string& str);
};

#endif // CSVPARSER_H
