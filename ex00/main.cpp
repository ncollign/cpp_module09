// ex00/main.cpp
#include "BitcoinExchange.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>   // std::strtod
#include <cctype>    // std::isspace
#include <limits>    // std::numeric_limits

// Petit trim local (indépendant de la classe)
static std::string trim(const std::string& s) {
    std::string::size_type a = 0, b = s.size();
    while (a < b && std::isspace(static_cast<unsigned char>(s[a]))) ++a;
    while (b > a && std::isspace(static_cast<unsigned char>(s[b-1]))) --b;
    return s.substr(a, b - a);
}

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Error: could not open file." << std::endl;
        return 1;
    }

    // Charge la base data.csv
    BitcoinExchange btc;
    if (!btc.loadDatabase("data.csv")) {
        std::cerr << "Error: could not open file." << std::endl;
        return 1;
    }

    // Ouvre le fichier d'entrée
    std::ifstream in(argv[1]);
    if (!in.is_open()) {
        std::cerr << "Error: could not open file." << std::endl;
        return 1;
    }

    // (Optionnel) stabiliser l'affichage si besoin de comparaison stricte
    // std::cout.setf(std::ios::fixed);
    // std::cout.precision(6);

    std::string raw;
    while (std::getline(in, raw)) {
        std::string line = trim(raw);
        if (line.empty()) continue;

        // ignore une éventuelle ligne d'entête
        if (line == "date | value") continue;

        // Parse "YYYY-MM-DD | value"
        std::string::size_type bar = line.find('|');
        if (bar == std::string::npos) {
            std::cerr << "Error: bad input => " << line << std::endl;
            continue;
        }
        // Refus d'un deuxième séparateur
        if (line.find('|', bar + 1) != std::string::npos) {
            std::cerr << "Error: bad input => " << line << std::endl;
            continue;
        }

        std::string date     = trim(line.substr(0, bar));
        std::string valueStr = trim(line.substr(bar + 1));

        // Parse nombre (garde NaN)
        char* endp = 0;
        double value = std::strtod(valueStr.c_str(), &endp);
        if (!endp || *endp != '\0') {
            std::cerr << "Error: bad input => " << line << std::endl;
            continue;
        }
        if (value != value) { // NaN
            std::cerr << "Error: bad input => " << line << std::endl;
            continue;
        }
        // (inf) sera traité par le test > 1000
        if (value <= 0.0) {
            std::cerr << "Error: not a positive number." << std::endl;
            continue;
        }
        if (value > 1000.0) {
            std::cerr << "Error: too large a number." << std::endl;
            continue;
        }

        // Récupération du taux (date exacte ou antérieure)
        try {
            double rate = btc.getRateForDate(date);
            double result = rate * value;
            std::cout << date << " => " << valueStr << " = " << result << std::endl;
        }
        catch (const InvalidDateError&) {
            std::cerr << "Error: bad input => " << line << std::endl;
        }
        catch (const NoEarlierDateError&) {
            std::cerr << "Error: bad input => " << line << std::endl;
        }
        catch (const DbEmptyError&) {
            std::cerr << "Error: could not open file." << std::endl;
            return 1;
        }
        catch (const std::exception&) {
            std::cerr << "Error: bad input => " << line << std::endl;
        }
    }
    return 0;
}
