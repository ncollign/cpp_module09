#include "BitcoinExchange.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <cctype>
#include <cstdlib>
#include <limits>

BitcoinExchange::BitcoinExchange() {}
BitcoinExchange::BitcoinExchange(const BitcoinExchange& other) { *this = other; }
BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange& other) {
	if (this != &other) this->_rates = other._rates;
	return *this;
}
BitcoinExchange::~BitcoinExchange() {}

// -- helpers --
static bool isLeapYear(int y) {
	return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

// Trim basique (espaces/CR/LF/tabs) aux extrémités
std::string BitcoinExchange::trim(const std::string& str) const {
	std::string::size_type a = 0, b = str.size();

	while (a < b && std::isspace(static_cast<unsigned char>(str[a])))
		++a;
	while (b > a && std::isspace(static_cast<unsigned char>(str[b - 1])))
		--b;

	return str.substr(a, b - a);
}

bool BitcoinExchange::isValidDate(const std::string& date) const {
	if (date.size() != 10 || date[4] != '-' || date[7] != '-')
		return false;

	for (size_t i = 0; i < date.size(); ++i) {
		if (i == 4 || i == 7) continue;
		if (!std::isdigit(static_cast<unsigned char>(date[i]))) return false;
	}

	const int y = std::atoi(date.substr(0, 4).c_str());
	const int m = std::atoi(date.substr(5, 2).c_str());
	const int d = std::atoi(date.substr(8, 2).c_str());

	if (m < 1 || m > 12)
		return false;

	static const int mdays[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
	int maxd = mdays[m - 1];

	if (m == 2 && isLeapYear(y))
		maxd = 29;

	if (d < 1 || d > maxd)
		return false;
	return true;
}

bool BitcoinExchange::loadDatabase(const std::string& path) {
	std::ifstream csv(path.c_str());

	if (!csv.is_open())
		return false;

	std::string line;
	bool anyInserted = false;

	while (std::getline(csv, line)) {
		std::string s = trim(line);

		if (s.empty())
			continue;

		if (s.size() >= 5 && s.compare(0, 5, "date,") == 0)
			continue;

		const std::string::size_type comma = s.find(',');
		if (comma == std::string::npos)
			continue;

		std::string date  = trim(s.substr(0, comma));
		std::string rateS = trim(s.substr(comma + 1));

		if (!isValidDate(date))
			continue;

		char* endp = 0;
		const double rate = std::strtod(rateS.c_str(), &endp);

		if (!endp || *endp != '\0')
			continue;
		if (rate != rate)
			continue;
		if (rate ==  std::numeric_limits<double>::infinity())
			continue;
		if (rate == -std::numeric_limits<double>::infinity())
			continue;
		if (rate < 0.0)
			continue;

		_rates[date] = rate;
		anyInserted = true;
	}
	return anyInserted;
}

double BitcoinExchange::getRateForDate(const std::string& date) const {
	if (_rates.empty())
		throw DbEmptyError();
	if (!isValidDate(date))
		throw InvalidDateError();

	std::map<std::string,double>::const_iterator it = _rates.lower_bound(date);

	if (it != _rates.end() && it->first == date)
		return it->second;

	// sinon, on prend la précédente (si elle existe)
	if (it == _rates.begin())
		throw NoEarlierDateError();
		
	--it;
	return it->second;
}
