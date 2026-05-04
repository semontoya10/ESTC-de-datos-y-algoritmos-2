// =============================================================================
// CSVParser.cpp - Implementacion del parser CSV
// Maneja campos entre comillas y valores vacios en TotalCharges
// Practica Final Integradora - ADA 2026/01
// =============================================================================
#include "CSVParser.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>

std::string CSVParser::trim(const std::string& str) {
    size_t start = str.find_first_not_of(" \t\r\n\"");
    size_t end = str.find_last_not_of(" \t\r\n\"");
    if (start == std::string::npos) return "";
    return str.substr(start, end - start + 1);
}

std::vector<std::string> CSVParser::splitLine(const std::string& line) {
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

std::vector<Customer> CSVParser::parse(const std::string& filename) {
    std::vector<Customer> customers;
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "================================================" << std::endl;
        std::cerr << "  ERROR: No se pudo abrir el archivo:" << std::endl;
        std::cerr << "  " << filename << std::endl;
        std::cerr << "================================================" << std::endl;
        std::cerr << "  Descargue el dataset de Kaggle:" << std::endl;
        std::cerr << "  https://www.kaggle.com/datasets/blastchar/telco-customer-churn" << std::endl;
        std::cerr << "  y coloquelo en la carpeta data/" << std::endl;
        std::cerr << "================================================" << std::endl;
        return customers;
    }

    std::string line;
    // Saltar la cabecera
    std::getline(file, line);

    int lineNum = 1;
    int skipped = 0;

    while (std::getline(file, line)) {
        lineNum++;
        if (line.empty() || line == "\r") continue;

        auto fields = splitLine(line);
        if (fields.size() < 21) {
            skipped++;
            continue;
        }

        Customer c;
        c.customerID = fields[0];
        c.gender = fields[1];

        try { c.seniorCitizen = std::stoi(fields[2]); }
        catch (...) { c.seniorCitizen = 0; }

        c.partner = fields[3];
        c.dependents = fields[4];

        try { c.tenure = std::stoi(fields[5]); }
        catch (...) { c.tenure = 0; }

        c.phoneService = fields[6];
        c.multipleLines = fields[7];
        c.internetService = fields[8];
        c.onlineSecurity = fields[9];
        c.onlineBackup = fields[10];
        c.deviceProtection = fields[11];
        c.techSupport = fields[12];
        c.streamingTV = fields[13];
        c.streamingMovies = fields[14];
        c.contract = fields[15];
        c.paperlessBilling = fields[16];
        c.paymentMethod = fields[17];

        try { c.monthlyCharges = std::stod(fields[18]); }
        catch (...) { c.monthlyCharges = 0.0; }

        // TotalCharges puede estar vacio (" ") para clientes con tenure = 0
        if (fields[19].empty() || fields[19] == " " || fields[19] == "") {
            c.totalCharges = 0.0;
        } else {
            try { c.totalCharges = std::stod(fields[19]); }
            catch (...) { c.totalCharges = 0.0; }
        }

        c.churn = fields[20];
        customers.push_back(c);
    }

    file.close();
    std::cout << "  Registros cargados exitosamente: " << customers.size() << std::endl;
    if (skipped > 0) {
        std::cout << "  Lineas omitidas (formato invalido): " << skipped << std::endl;
    }
    return customers;
}
