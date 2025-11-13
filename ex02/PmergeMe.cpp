#include "PmergeMe.hpp"
#include <climits>
#include <cstdlib>
#include <algorithm>

PmergeMe::PmergeMe() {}
PmergeMe::PmergeMe(const PmergeMe& other) { *this = other; }
PmergeMe& PmergeMe::operator=(const PmergeMe& other) {
	(void)other;
	return *this;
}
PmergeMe::~PmergeMe() {}

bool PmergeMe::isAllDigits(const std::string& s) const {
	if (s.empty())
		return false;
	for (size_t i = 0; i < s.size(); ++i) {
		if (s[i] < '0' || s[i] > '9')
			return false;
	}
	return true;
}

std::vector<int> PmergeMe::parseArgs(int argc, char **argv) {
	if (argc <= 1)
		throw std::runtime_error("Error");

	std::vector<int> out;

	for (int i = 1; i < argc; ++i) {
		std::string token = argv[i];

		if (!isAllDigits(token))
			throw std::runtime_error("Error");

		char* endp = 0;
		long num = std::strtol(token.c_str(), &endp, 10);
		if (!endp || *endp != '\0')
			throw std::runtime_error("Error");
		if (num < 0 || num > INT_MAX)
			throw std::runtime_error("Error");

		// (Optionnel) check doublons plus tard au moment du tri

		out.push_back(static_cast<int>(num));
	}
	return out;
}

template<typename T>
void PmergeMe::makePairs(const T& container,
                         std::vector< std::pair<int,int> >& pairs,
                         bool& hasOdd,
                         int& oddElement)
{
	pairs.clear();
	hasOdd = false;

	typename T::const_iterator it = container.begin();
	while (it != container.end()) {
		int first = *it;
		++it; 

		if (it == container.end()) {
			hasOdd = true;
			oddElement = first;
			break;
		}

		int second = *it;
		++it;

		if (first < second)
			pairs.push_back(std::make_pair(first, second));
		else
			pairs.push_back(std::make_pair(second, first));
	}
}

template<typename T>
void PmergeMe::binaryInsert(T& container, int value) {
	typename T::iterator it = std::lower_bound(container.begin(), container.end(), value);
	container.insert(it, value);
}

template<typename T>
void PmergeMe::fordJohnsonSort(T& container) {
	if (container.size() <= 1)
		return;

	std::vector<std::pair<int, int> > pairs;
	bool hasOdd = false;
	int oddElement = 0;

	makePairs(container, pairs, hasOdd, oddElement);

	T mainChain;
	std::vector<int> pendings;

	for (size_t i = 0; i < pairs.size(); ++i) {
		int small = pairs[i].first;
		int big = pairs[i].second;

		pendings.push_back(small);
		mainChain.push_back(big);
	}

	std::sort(mainChain.begin(), mainChain.end());

	for (size_t i = 0; i < pendings.size(); ++i) {
		binaryInsert(mainChain, pendings[i]);
	}

	if (hasOdd) {
		binaryInsert(mainChain, oddElement);
	}

	container = mainChain;
}

template void PmergeMe::fordJohnsonSort<std::vector<int> >(std::vector<int>&);
template void PmergeMe::fordJohnsonSort<std::deque<int> >(std::deque<int>&);
