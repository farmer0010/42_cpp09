#include "PmergeMe.hpp"

PmergeMe::PmergeMe() {}

PmergeMe::PmergeMe(const PmergeMe& other)
{
    *this = other;
}

PmergeMe& PmergeMe::operator=(const PmergeMe& other)
{
    if (this != &other)
    {
        this->_vec = other._vec;
        this->_deq = other._deq;
    }
    return *this;
}

PmergeMe::~PmergeMe() {}

void PmergeMe::printVector(const std::vector<int>& arr, const std::string& msg) const
{
    std::cout << msg << " ";
    size_t limit = arr.size() > 5 ? 5 : arr.size();
    for (size_t i = 0; i < limit; ++i)
        std::cout << arr[i] << " ";
    if (arr.size() > 5)
        std::cout << "[...]";
    std::cout << std::endl;
}

std::vector<int> PmergeMe::generateJacob(int n)
{
    std::vector<int> jacob;
    jacob.push_back(0);
    jacob.push_back(1);
    int last = 1;
    while (last < n)
    {
        int next = jacob[jacob.size() - 1] + 2 * jacob[jacob.size() - 2];
        jacob.push_back(next);
        last = next;
    }
    return jacob;
}

void PmergeMe::sortVector(std::vector<int>& arr)
{
    if (arr.size() < 2) return;
    bool hasStraggler = arr.size() % 2 != 0;
    int straggler = -1;
    if (hasStraggler)
    {
        straggler = arr.back();
        arr.pop_back();
    }
    std::vector<std::pair<int, int> > pairs;
    for (size_t i = 0; i < arr.size(); i += 2)
    {
        if (arr[i] > arr[i + 1])
            pairs.push_back(std::make_pair(arr[i], arr[i + 1]));
        else
            pairs.push_back(std::make_pair(arr[i + 1], arr[i]));
    }
    std::sort(pairs.begin(), pairs.end());
    std::vector<int> mainChain;
    std::vector<int> pending;
    for (size_t i = 0; i < pairs.size(); ++i)
    {
        mainChain.push_back(pairs[i].first);
        pending.push_back(pairs[i].second);
    }
    mainChain.insert(mainChain.begin(), pending[0]);
    std::vector<int> jacob = generateJacob(pending.size());
    size_t lastPos = 1;
    size_t jacobIdx = 3;
    while (lastPos < pending.size())
    {
        size_t currPos = (jacobIdx < jacob.size()) ? jacob[jacobIdx] : pending.size();
        if (currPos > pending.size()) currPos = pending.size();
        for (size_t i = currPos; i > lastPos; --i)
        {
            int target = pending[i - 1];
            std::vector<int>::iterator it = std::lower_bound(mainChain.begin(), mainChain.end(), target);
            mainChain.insert(it, target);
        }
        lastPos = currPos;
        jacobIdx++;
    }
    if (hasStraggler)
    {
        std::vector<int>::iterator it = std::lower_bound(mainChain.begin(), mainChain.end(), straggler);
        mainChain.insert(it, straggler);
    }
    arr = mainChain;
}

void PmergeMe::sortDeque(std::deque<int>& arr)
{
    if (arr.size() < 2) return;
    bool hasStraggler = arr.size() % 2 != 0;
    int straggler = -1;
    if (hasStraggler)
    {
        straggler = arr.back();
        arr.pop_back();
    }
    std::deque<std::pair<int, int> > pairs;
    for (size_t i = 0; i < arr.size(); i += 2)
    {
        if (arr[i] > arr[i + 1])
            pairs.push_back(std::make_pair(arr[i], arr[i + 1]));
        else
            pairs.push_back(std::make_pair(arr[i + 1], arr[i]));
    }
    std::sort(pairs.begin(), pairs.end());
    std::deque<int> mainChain;
    std::deque<int> pending;
    for (size_t i = 0; i < pairs.size(); ++i)
    {
        mainChain.push_back(pairs[i].first);
        pending.push_back(pairs[i].second);
    }
    mainChain.push_front(pending[0]);
    std::vector<int> jacob = generateJacob(pending.size());
    size_t lastPos = 1;
    size_t jacobIdx = 3;
    while (lastPos < pending.size())
    {
        size_t currPos = (jacobIdx < jacob.size()) ? jacob[jacobIdx] : pending.size();
        if (currPos > pending.size()) currPos = pending.size();
        for (size_t i = currPos; i > lastPos; --i)
        {
            int target = pending[i - 1];
            std::deque<int>::iterator it = std::lower_bound(mainChain.begin(), mainChain.end(), target);
            mainChain.insert(it, target);
        }
        lastPos = currPos;
        jacobIdx++;
    }
    if (hasStraggler)
    {
        std::deque<int>::iterator it = std::lower_bound(mainChain.begin(), mainChain.end(), straggler);
        mainChain.insert(it, straggler);
    }
    arr = mainChain;
}

void PmergeMe::execute(int ac, char **av)
{
    if (ac < 2)
    {
        std::cerr << "Error" << std::endl;
        return;
    }
    for (int i = 1; i < ac; ++i)
    {
        std::stringstream ss(av[i]);
        std::string token;
        while (ss >> token)
        {
            for (size_t j = 0; j < token.length(); ++j)
            {
                if (!isdigit(token[j]) && token[0] != '+')
                {
                    std::cerr << "Error" << std::endl;
                    return;
                }
            }
            long val = std::atol(token.c_str());
            if (val <= 0 || val > 2147483647)
            {
                std::cerr << "Error" << std::endl;
                return;
            }
            if (std::find(_vec.begin(), _vec.end(), static_cast<int>(val)) != _vec.end())
            {
                std::cerr << "Error" << std::endl;
                return;
            }
            _vec.push_back(static_cast<int>(val));
            _deq.push_back(static_cast<int>(val));
        }
    }

    printVector(_vec, "Before:");

    struct timeval start, end;

    gettimeofday(&start, NULL);
    sortVector(_vec);
    gettimeofday(&end, NULL);
    long vecTime = (end.tv_sec - start.tv_sec) * 1000000 + (end.tv_usec - start.tv_usec);

    gettimeofday(&start, NULL);
    sortDeque(_deq);
    gettimeofday(&end, NULL);
    long deqTime = (end.tv_sec - start.tv_sec) * 1000000 + (end.tv_usec - start.tv_usec);

    printVector(_vec, "After:");
    std::cout << "Time to process a range of " << _vec.size() << " elements with std::vector : " << vecTime << " us" << std::endl;
    std::cout << "Time to process a range of " << _deq.size() << " elements with std::deque  : " << deqTime << " us" << std::endl;
}
