/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jomanuel <jomanuel@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 10:29:07 by jomanuel          #+#    #+#             */
/*   Updated: 2026/12/23 15:01:25 by jomanuel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PMERGEME_HPP
# define PMERGEME_HPP

#include <iostream>
#include <vector>
#include <deque>
#include <ctime>
#include <algorithm>
#include <utility>
#include <climits>
#include <sstream>
#include <stdexcept>
#include <string>

class PmergeMe
{
    public:
        PmergeMe();
        PmergeMe(const PmergeMe &other);
        PmergeMe &operator=(const PmergeMe &other);
        ~PmergeMe();

        void sort(int argc, char **argv);

    private:
        std::vector<int> _vector;
        std::deque<int> _deque;

        void _sortVector(std::vector<int> &vec);
        void _sortDeque(std::deque<int> &deq);
};

#endif