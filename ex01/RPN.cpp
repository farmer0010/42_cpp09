#include "RPN.hpp"

RPN::RPN() {}

RPN::RPN(const RPN& other)
{
    *this = other;
}

RPN& RPN::operator=(const RPN& other)
{
    if(this != &other)
    {
        this->_stack = other._stack;
    }
    return *this;
}

RPN::~RPN() {}

void RPN::compute(char op)
{
    if(_stack.size() < 2)
        throw std::runtime_error("Error");

    int v2 = _stack.top();
    _stack.pop();
    int v1 = _stack.top();
    _stack.pop();

    if(op == '+')
        _stack.push(v1 + v2);
    else if(op == '-')
        _stack.push(v1 - v2);
    else if(op == '*')
        _stack.push(v1 * v2);
    else if(op == '/')
    {
        if(v2 == 0)
            throw std::runtime_error("Error");
        _stack.push(v1 / v2);
    }
}

void RPN::evaluate(const std::string& expr)
{
    try
    {
        for(size_t i = 0; i < expr.length(); ++i)
        {
            char c = expr[i];

            if(c == ' ')
                continue;
            else if(c >= '0' && c <= '9')
                _stack.push(c - '0');
            else if(c == '+' || c == '-' || c == '*' || c == '/')
                compute(c);
            else
                throw std::runtime_error("Error");
        }

        if(_stack.size() != 1)
            throw std::runtime_error("Error");

        std::cout << _stack.top() << std::endl;
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
    }
}
