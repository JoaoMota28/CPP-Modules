/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jomanuel <jomanuel@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 10:29:17 by jomanuel          #+#    #+#             */
/*   Updated: 2026/12/23 15:01:22 by jomanuel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"

PmergeMe::PmergeMe() : _vector(), _deque() { }

PmergeMe::~PmergeMe() { }

PmergeMe::PmergeMe(const PmergeMe &other) : _vector(other._vector), _deque(other._deque) { }

PmergeMe &PmergeMe::operator=(const PmergeMe &other)
{
    if (this != &other)
    {
        _vector = other._vector;
        _deque = other._deque;
    }
    return *this;
}

static void parseArgs(int argc, char **argv, std::vector<int> &values)
{
    for (int i = 1; i < argc; ++i)
    {
        std::istringstream iss(argv[i]);
        std::string token;
        bool foundNumber = false;
        while (iss >> token)
        {
            foundNumber = true;
            int num = 0;
            for (std::size_t j = 0; j < token.size(); ++j)
            {
                if (token[j] < '0' || token[j] > '9')
                    throw std::runtime_error("Error");
                int digit = token[j] - '0';
                if (num > (INT_MAX - digit) / 10)
                    throw std::runtime_error("Error");
                num = num * 10 + digit;
            }

            values.push_back(num);
        }
        
        if (!foundNumber)
            throw std::runtime_error("Error");
    }

    if (values.empty())
        throw std::runtime_error("Error");
}

static void vectorJacobsthalInsert(std::vector<int> *a, std::vector<int> *b)
{
    int prev_jacobsthal = 1;
    int curr_jacobsthal = 1;

    a->insert(a->begin(), (*b)[0]);
    int inserted = 1;
    
    while (prev_jacobsthal < static_cast<int>(b->size()))
    {
        for (int i = std::min(curr_jacobsthal, static_cast<int>(b->size())) - 1; i >= prev_jacobsthal; --i)
        {
            int value_to_insert = (*b)[i];
            int bound = std::min(static_cast<int>(a->size()), inserted + i);
            std::vector<int>::iterator it = std::lower_bound(a->begin(), a->begin() + bound, value_to_insert);
            a->insert(it, value_to_insert);
            ++inserted;
        }
        
        int temp_jacobsthal = prev_jacobsthal;
        prev_jacobsthal = curr_jacobsthal;
        curr_jacobsthal = (temp_jacobsthal * 2) + curr_jacobsthal;
    }
}

static void dequeJacobsthalInsert(std::deque<int> *a, std::deque<int> *b)
{
    int prev_jacobsthal = 1;
    int curr_jacobsthal = 1;

    a->push_front((*b)[0]);
    int inserted = 1;

    while (prev_jacobsthal < static_cast<int>(b->size()))
    {
        for (int i = std::min(curr_jacobsthal, static_cast<int>(b->size())) - 1; i >= prev_jacobsthal; --i)
        {
            int value_to_insert = (*b)[i];
            int bound = std::min(static_cast<int>(a->size()), inserted + i);
            std::deque<int>::iterator it = std::lower_bound(a->begin(), a->begin() + bound, value_to_insert);
            a->insert(it, value_to_insert);
            ++inserted;
        }
        
        int temp_jacobsthal = prev_jacobsthal;
        prev_jacobsthal = curr_jacobsthal;
        curr_jacobsthal = (temp_jacobsthal * 2) + curr_jacobsthal;
    }
}

void PmergeMe::_sortVector(std::vector<int> &vec)
{
    if (vec.size() <= 1)
        return;
    
    std::vector<int> a;
    std::vector<int> b;
    std::vector<std::pair<int, int> > pairs;
    bool hasStraggler = false;
    int straggler = 0;
    
    for (size_t i = 0; i + 1 < vec.size(); i += 2)
    {
        if (vec[i] > vec[i + 1])
        {
            a.push_back(vec[i]);
            pairs.push_back(std::make_pair(vec[i], vec[i + 1]));
        }
        else
        {
            a.push_back(vec[i + 1]);
            pairs.push_back(std::make_pair(vec[i + 1], vec[i]));
        }
    }
    
    if (vec.size() % 2 != 0)
    {
        hasStraggler = true;
        straggler = vec.back();
    }

    _sortVector(a);
    
    std::vector<bool> used(pairs.size(), false);
    for (size_t i = 0; i < a.size(); ++i)
    {
        for (size_t j = 0; j < pairs.size(); ++j)
        {
            if (!used[j] && pairs[j].first == a[i])
            {
                b.push_back(pairs[j].second);
                used[j] = true;
                break;
            }
        }
    }

    if (hasStraggler)
        b.push_back(straggler);
    
    vectorJacobsthalInsert(&a, &b);
    vec = a;
}

void PmergeMe::_sortDeque(std::deque<int> &deq)
{
    if (deq.size() <= 1)
        return;
        
    std::deque<int> a;
    std::deque<int> b;
    std::deque<std::pair<int, int> > pairs;
    bool hasStraggler = false;
    int straggler = 0;
    
    for (size_t i = 0; i + 1 < deq.size(); i += 2)
    {
        if (deq[i] > deq[i + 1])
        {
            a.push_back(deq[i]);
            pairs.push_back(std::make_pair(deq[i], deq[i + 1]));
        }
        else
        {
            a.push_back(deq[i + 1]);
            pairs.push_back(std::make_pair(deq[i + 1], deq[i]));
        }
    }

    if (deq.size() % 2 != 0)
    {
        hasStraggler = true;
        straggler = deq.back();
    }
    
    _sortDeque(a);

    std::deque<bool> used(pairs.size(), false);
    for (size_t i = 0; i < a.size(); ++i)
    {
        for (size_t j = 0; j < pairs.size(); ++j)
        {
            if (!used[j] && pairs[j].first == a[i])
            {
                b.push_back(pairs[j].second);
                used[j] = true;
                break;
            }
        }
    }
    
    if (hasStraggler)
        b.push_back(straggler);
    
    dequeJacobsthalInsert(&a, &b);
    deq = a;
}

void PmergeMe::sort(int argc, char **argv)
{
    std::vector<int> values;
    parseArgs(argc, argv, values);
    std::cout << "Before: ";
    for (std::size_t i = 0; i < values.size(); ++i)
    {
        std::cout << values[i];
        if (i != values.size() - 1)
            std::cout << " ";
    }
    std::cout << std::endl;

    clock_t startVector = clock();
    _vector.assign(values.begin(), values.end());
    _sortVector(_vector);
    clock_t endVector = clock();
    
    clock_t startDeque = clock();
    _deque.assign(values.begin(), values.end());
    _sortDeque(_deque);
    clock_t endDeque = clock();

    std::cout << "After: ";
    for (std::size_t i = 0; i < _vector.size(); ++i)
    {
        std::cout << _vector[i];
        if (i != _vector.size() - 1)
            std::cout << " ";
    }
    std::cout << std::endl;

    std::cout << "Time to process a range of " << _vector.size() << " elements with std::vector : "
              << static_cast<double>(endVector - startVector) / CLOCKS_PER_SEC * 1000000 << " us" << std::endl;
    std::cout << "Time to process a range of " << _deque.size() << " elements with std::deque : "
              << static_cast<double>(endDeque - startDeque) / CLOCKS_PER_SEC * 1000000 << " us" << std::endl;
}
