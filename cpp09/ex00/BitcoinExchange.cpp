/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jomanuel <jomanuel@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 12:41:57 by jomanuel          #+#    #+#             */
/*   Updated: 2026/12/22 13:10:40 by jomanuel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange() : _data() { parseData("data.csv"); }

BitcoinExchange::BitcoinExchange(const std::string& filename) : _data() { parseData(filename); }

BitcoinExchange::~BitcoinExchange() { }

BitcoinExchange::BitcoinExchange(const BitcoinExchange& other) : _data(other._data) { }

BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange& other) {
    if (this != &other) {
        this->_data = other._data;
    }
    return *this;
}

bool BitcoinExchange::isValidDate(const std::string& date) {
    if (date.length() != 10) {
        return false;
    }

	for (size_t i = 0; i < date.length(); ++i) {
		if (i == 4 || i == 7) {
			if (date[i] != '-')
				return false;
		} else {
			if (!std::isdigit(date[i]))
				return false;
		}
	}

    int year = std::atoi(date.substr(0, 4).c_str());
    int month = std::atoi(date.substr(5, 2).c_str());
    int day = std::atoi(date.substr(8, 2).c_str());

    if (month < 1 || month > 12 || day < 1 || day > 31) {
        return false;
    }

    if ((month == 4 || month == 6 || month == 9 || month == 11) && day > 30) {
        return false;
    }
    if (month == 2) {
        bool isLeapYear = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        if ((isLeapYear && day > 29) || (!isLeapYear && day > 28)) {
            return false;
        }
    }

    return true;
}

double BitcoinExchange::parseValue(const std::string& value) {
	for (size_t i = 0; i < value.length(); ++i) {
		if (!std::isdigit(value[i]) && value[i] != '.' && value[i] != '-') {
			throw std::runtime_error("Invalid value format.");
		}
	}
    char* endPtr = NULL;
    double result = std::strtod(value.c_str(), &endPtr);
    if (endPtr == value.c_str() || *endPtr != '\0') {
        throw std::runtime_error("Invalid value format.");
    }
    return result;
}

void BitcoinExchange::parseData(const std::string& filename) {
    std::ifstream file(filename.c_str());
    if (!file.is_open()) {
        throw std::runtime_error("Error: Could not open file " + filename);
    }

    std::string line;
    std::getline(file, line);
    
    while (std::getline(file, line)) {
        size_t commaPos = line.find(',');
        if (commaPos == std::string::npos) {
            throw std::runtime_error("Error: Invalid line format in file " + filename);
        }

        std::string date = line.substr(0, commaPos);
        if (!isValidDate(date)) {
            throw std::runtime_error("Error: Invalid date format in file " + filename + " for date " + date);
        }
        
        std::string rateValue = line.substr(commaPos + 1);
		
        try {
            double rate = parseValue(rateValue);
			if (rate < 0) {
				throw std::runtime_error("Error: Negative rate value in file " + filename + " for date " + date);
			}
			_data[date] = rate;
		} catch (const std::runtime_error& e) {
			throw std::runtime_error("Error: Invalid rate value in file " + filename + " for date " + date + ": " + e.what());
		}
    }
}

double BitcoinExchange::getRate(const std::string& date) const {
    std::map<std::string, double>::const_iterator it = _data.upper_bound(date);
    if (it == _data.begin()) {
        throw std::runtime_error("Error: No rate available for date " + date);
    }
    --it;
    return it->second;
}



void BitcoinExchange::processFile(const std::string& filename) const {
	std::ifstream file(filename.c_str());
	if (!file.is_open()) {
		throw std::runtime_error("Error: could not open file.");
	}

	std::string line;
	bool firstLine = true;
	std::cout << std::setprecision(10);

	while (std::getline(file, line)) {
		if (firstLine) {
			firstLine = false;
			if (line == "date | value")
				continue;
		}
		
		size_t separatorPos = line.find(" | ");
		if (separatorPos == std::string::npos) {
			std::cout << "Error: bad input => " << line << std::endl;
			continue;
		}
		
		std::string date = line.substr(0, separatorPos);
		if (!isValidDate(date)) {
			std::cout << "Error: bad input => " << line << std::endl;
			continue;
		}
		
		std::string value = line.substr(separatorPos + 3);
		if (value.empty()) {
			std::cout << "Error: bad input => " << line << std::endl;
			continue;
		}
		
		double amount;
		try {
			amount = parseValue(value);
		} catch (const std::runtime_error& e) {
			std::cout << "Error: bad input => " << line << std::endl;
			continue;
		}

		if (amount < 0) {
			std::cout << "Error: not a positive number." << std::endl;
			continue;
		}

		if (amount > 1000) {
			std::cout << "Error: too large a number." << std::endl;
			continue;
		}

		try {
			double rate = getRate(date);
			std::cout << date << " => " << amount << " = " << (amount * rate) << std::endl;
		} catch (const std::runtime_error& e) {
			std::cout << e.what() << std::endl;
		}
	}
}
