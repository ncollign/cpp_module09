#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <vector>
#include <deque>
#include <string>
#include <stdexcept>
#include <iostream>
#include <ctime>

class PmergeMe {
public:
	PmergeMe();
	PmergeMe(const PmergeMe& other);
	PmergeMe& operator=(const PmergeMe& other);
	~PmergeMe();

	// Parse & validation des arguments -> std::vector<int> de base
	std::vector<int> parseArgs(int argc, char **argv);

	// Tri Ford-Johnson générique (vector, deque)
	template<typename T>
	void fordJohnsonSort(T& container);

private:
	bool isAllDigits(const std::string& s) const;
	
	template<typename T>
	void makePairs(const T& container, std::vector<std::pair<int,int> >& pairs, bool& hasOdd, int& oddElement);

	template<typename T>
	void binaryInsert(T& container, int value);
};

#endif
