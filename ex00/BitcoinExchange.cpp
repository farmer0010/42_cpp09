#include "BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange()
{
    loadDataBase();
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange& other)
{
    *this = other;
}

BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange& other)
{
    if (this != &other)
    {
        this->_data = other._data;
    }
    return *this;
}

BitcoinExchange::~BitcoinExchange() {}

bool BitcoinExchange::loadDataBase()
{
    std::ifstream file("data.csv");

    if(!file.is_open())
    {
        std::cerr << "Error: could not open data.csv" << std::endl;
        return false;
    }
    std::string line;
    std::getline(file, line);

    while(std::getline(file, line))
    {
        size_t commaPos = line.find(',');
        if(commaPos == std::string::npos)
            continue;
        std::string date = line.substr(0, commaPos);
        std::string rateStr = line.substr(commaPos + 1);

        double rate = std::atof(rateStr.c_str());
        _data[date] = rate;
    }
    file.close();
    return true;
}

bool BitcoinExchange::isValidDate(const std::string& date) const
{
    if(date.length() != 10 || date[4] != '-' || date[7] != '-')
        return false;

    int year;
    int month;
    int day;

    std::stringstream sYear(date.substr(0, 4));
    std::stringstream sMonth(date.substr(5, 2));
    std::stringstream sDay(date.substr(8, 2));

    if(!(sYear >> year) || !(sMonth >> month) || !(sDay >> day))
        return false;

    if(month < 1 || month > 12 || year < 1 || day < 1 || day > 31)
        return false;

    int inMonth[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))
        inMonth[2] = 29;

    if(day > inMonth[month])
        return false;

    return true;
}

void BitcoinExchange::processInput(const std::string& filename)
{
    std::ifstream file(filename.c_str());

    if(!file.is_open())
    {
        std::cerr << "Error: could not open file." << std::endl;
        return;
    }
    std::string line;
    std::getline(file, line);

    while(std::getline(file, line))
    {
        size_t pipePos = line.find('|');
        if(pipePos == std::string::npos)
        {
            std::cerr << "Error: bad input => " << line << std::endl;
            continue;
        }
        std::string date = line.substr(0, pipePos - 1);
        std::string valStr = line.substr(pipePos + 1);

        if(!isValidDate(date))
        {
            std::cerr << "Error: bad input => " << date << std::endl;
            continue;
        }

        char* endptr;
        double val = std::strtod(valStr.c_str(), &endptr);

        if (val < 0)
        {
            std::cerr << "Error: not a positive number." << std::endl;
        }
        else if(val > 1000)
        {
            std::cerr << "Error: too large a number." << std::endl;
        }
        else
        {
            std::map<std::string, double>::iterator it = _data.upper_bound(date);
            if(it == _data.begin())
            {
                std::cerr << "Error: no data found for this date or earlier." << std::endl;
                continue;
            }
            --it;
            std::cout << date << " => " << val << " = " << val * it->second << std::endl;
        }
    }
}
