#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <map>
#include <string>

class BitcoinExchange {
public:
	BitcoinExchange();
	BitcoinExchange(const BitcoinExchange& other);
	BitcoinExchange& operator=(const BitcoinExchange& other);
	~BitcoinExchange();

	bool loadDatabase(const std::string& path);
	double getRateForDate(const std::string& date) const;

private:
	std::map<std::string, double> _rates;

	// Fonctions utilitaires à implémenter
	bool isValidDate(const std::string& date) const;
	std::string trim(const std::string& str) const;
};

// Exceptions
struct DbEmptyError        : public std::exception {
	const char* what() const throw() {
		return "empty database";
	}
};

struct InvalidDateError    : public std::exception {
	const char* what() const throw() {
		return "invalid date";
	}
};

struct NoEarlierDateError  : public std::exception {
	const char* what() const throw() {
		return "no earlier date";
	}
};

#endif
