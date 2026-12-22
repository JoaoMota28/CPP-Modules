/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jomanuel <jomanuel@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 12:41:59 by jomanuel          #+#    #+#             */
/*   Updated: 2026/12/22 13:10:54 by jomanuel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <stdexcept>
#include <cstdlib>
#include <iomanip>
#include <cctype>

class BitcoinExchange {
    
    public:
        BitcoinExchange();
        BitcoinExchange(const std::string& filename);
        ~BitcoinExchange();
        BitcoinExchange(const BitcoinExchange& other);
        BitcoinExchange& operator=(const BitcoinExchange& other);
        
        double getRate(const std::string& date) const;
        void processFile(const std::string& filename) const;

    private:
        std::map<std::string, double> _data;

        void parseData(const std::string& filename);
        static bool isValidDate(const std::string& date);
        static double parseValue(const std::string& value);
};

#endif