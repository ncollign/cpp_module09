#include "PmergeMe.hpp"

int main(int argc, char **argv) {
	try {
		PmergeMe pm;

		std::vector<int> vec = pm.parseArgs(argc, argv);
		std::deque<int>  deq(vec.begin(), vec.end());

		std::cout << "Before: ";
		for (size_t i = 0; i < vec.size(); ++i)
			std::cout << vec[i] << " ";
		std::cout << std::endl;

		clock_t start, end;

		// VECTOR
		start = clock();
		pm.fordJohnsonSort(vec);
		end = clock();
		double vecTime = double(end - start) / CLOCKS_PER_SEC * 1000.0;

		// DEQUE
		start = clock();
		pm.fordJohnsonSort(deq);
		end = clock();
		double deqTime = double(end - start) / CLOCKS_PER_SEC * 1000.0;

		std::cout << "After: ";
		for (size_t i = 0; i < vec.size(); ++i)
			std::cout << vec[i] << " ";
		std::cout << std::endl;

		std::cout << "Time to process a range of "
		          << vec.size() << " elements with std::vector : "
		          << vecTime << " ms" << std::endl;

		std::cout << "Time to process a range of "
		          << deq.size() << " elements with std::deque  : "
		          << deqTime << " ms" << std::endl;
	}
	catch (std::exception&) {
		std::cerr << "Error" << std::endl;
	}
}
