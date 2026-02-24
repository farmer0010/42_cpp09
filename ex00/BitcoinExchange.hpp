#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <iostream>
#include <map>
#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>

class BitcoinExchange
{
private:
	std::map<std::string, double> _data;

	bool isValidDate(const std::string& date) const;
	bool isValidValue(const float value) const;
	bool loadDataBase();
public:
	BitcoinExchange();
	BitcoinExchange(const BitcoinExchange& other);
	BitcoinExchange& operator=(const BitcoinExchange& other);
	~BitcoinExchange();

	void processInput(const std::string& filename);
};

#endif
