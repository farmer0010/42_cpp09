#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <iostream>
#include <vector>
#include <deque>
#include <string>
#include <sstream>
#include <stdexcept>
#include <sys/time.h>
#include <algorithm>

class PmergeMe
{
private:
	std::vector<int> _vec;
	std::deque<int> _deq;

	void sortVector(std::vector<int>& arr);
	void sortDeque(std::deque<int>& arr);

	std::vector<int> generateJacob(int n);

	void printVector(const std::vector<int>& arr, const std::string& msg) const;

public:
	PmergeMe();
	PmergeMe(const PmergeMe& other);
	PmergeMe& operator=(const PmergeMe& other);
	~PmergeMe();

	void execute(int ac, char **av);
};

#endif
