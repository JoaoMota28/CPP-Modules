/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jomanuel <jomanuel@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 14:44:46 by jomanuel          #+#    #+#             */
/*   Updated: 2026/12/22 15:27:57 by jomanuel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"

RPN::RPN() : _stack() { }

RPN::~RPN() { }

RPN::RPN(const RPN& other) : _stack(other._stack) { }

RPN& RPN::operator=(const RPN& other) {
    if (this != &other) {
        this->_stack = other._stack;
    }
    return *this;
}

void RPN::performOperation(char op) {
    if (_stack.size() < 2) {
        throw std::runtime_error("Error: insufficient operands.");
    }

    long b = _stack.top();
    _stack.pop();
    long a = _stack.top();
    _stack.pop();

    long result;
    switch (op) {
        case '+':
            result = a + b;
            break;
        case '-':
            result = a - b;
            break;
        case '*':
            result = a * b;
            break;
        case '/':
            if (b == 0) {
                throw std::runtime_error("Error: division by zero.");
            }
            result = a / b;
            break;
        default:
            throw std::runtime_error("Error: invalid operator.");
    }
    
    if (result < std::numeric_limits<int>::min() || result > std::numeric_limits<int>::max()) {
        throw std::runtime_error("Error: integer overflow.");
    }

    _stack.push(static_cast<int>(result));
}

void RPN::evaluate(const std::string& expression) {
    std::istringstream iss(expression);
    std::string token;

    while (iss >> token) {
        if (token.length() == 1 && std::isdigit(token[0])) {
            _stack.push(token[0] - '0');
        } else if (token.length() == 1 && (token[0] == '+' || token[0] == '-' || token[0] == '*' || token[0] == '/')) {
            performOperation(token[0]);
        } else {
            throw std::runtime_error("Error: invalid token.");
        }
    }

    if (_stack.size() != 1) {
        throw std::runtime_error("Error: invalid expression.");
    }

    std::cout << _stack.top() << std::endl;
}
