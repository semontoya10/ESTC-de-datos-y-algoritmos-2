// =============================================================================
// parser.cpp - Implementacion del parser CSV
// Practica Final Integradora - ADA 2026/05
// =============================================================================
#include "parser.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>

std::string Parser::trim(const std::string& str) {
    size_t start = str.find_first_not_of(" \t\r\n\"");
    size_t end = str.find_last_not_of(" \t\r\n\"");
    if (start == std::string::npos) return "";
    return str.substr(start, end - start + 1);
}

std::vector<std::string> Parser::splitLine(const std::string& line) {
    std::vector<std::string> fields;
    std::string field;
    bool inQuotes = false;

    for (size_t i = 0; i < line.size(); i++) {
        char c = line[i];
        if (c == '"') {
            inQuotes = !inQuotes;
        } else if (c == ',' && !inQuotes) {
            fields.push_back(trim(field));
            field.clear();
        } else {
            field += c;
        }
    }
    fields.push_back(trim(field));
    return fields;
}

std::vector<Customer> Parser::parse(const std::string& filename) {
    std::vector<Customer> customers;
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "================================================" << std::endl;
        std::cerr << "  ERROR: No se pudo abrir el archivo:" << std::endl;
        std::cerr << "  " << filename << std::endl;
        std::cerr << "================================================" << std::endl;
        return customers;
    }

    std::string line;
    std::getline(file, line); // Saltar cabecera

    while (std::getline(file, line)) {
        if (line.empty()) continue;
        std::vector<std::string> f = splitLine(line);
        if (f.size() < 21) continue;

        Customer c;
        c.customerID = f[0];
        c.gender = f[1];
        c.seniorCitizen = std::stoi(f[2]);
        c.partner = f[3];
        c.dependents = f[4];
        c.tenure = std::stoi(f[5]);
        c.phoneService = f[6];
        c.multipleLines = f[7];
        c.internetService = f[8];
        c.onlineSecurity = f[9];
        c.onlineBackup = f[10];
        c.deviceProtection = f[11];
        c.techSupport = f[12];
        c.streamingTV = f[13];
        c.streamingMovies = f[14];
        c.contract = f[15];
        c.paperlessBilling = f[16];
        c.paymentMethod = f[17];
        c.monthlyCharges = std::stod(f[18]);
        c.totalCharges = f[19];
        c.churn = f[20];
        customers.push_back(c);
    }
    return customers;
}
