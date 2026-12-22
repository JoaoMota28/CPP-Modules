/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jomanuel <jomanuel@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 14:44:48 by jomanuel          #+#    #+#             */
/*   Updated: 2026/12/22 15:28:42 by jomanuel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RPN_HPP
#define RPN_HPP

#include <iostream>
#include <stack>
#include <list>
#include <sstream>
#include <string>
#include <limits>
#include <stdexcept>
#include <cctype>

class RPN {
    public:
        RPN();
        ~RPN();
        RPN(const RPN& other);
        RPN& operator=(const RPN& other);

        void evaluate(const std::string& expression);

    private:
        typedef std::stack<int, std::list<int> > Stack;
        Stack _stack;
        
        void performOperation(char op);
};

#endif
