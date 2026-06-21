/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   span.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/21 13:59:43 by reriebsc          #+#    #+#             */
/*   Updated: 2026/06/21 15:34:03 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "span.hpp"

Span::Span() : _numbers(), _maxSize(0)
{
}

Span::Span(unsigned int N) : _numbers(), _maxSize(N)
{
}

Span::Span(const Span &other) : _numbers(other._numbers), _maxSize(other._maxSize)
{
}

Span::~Span()
{
}

Span &Span::operator=(const Span &other)
{
    if (this != &other)
    {
        _numbers = other._numbers;
        _maxSize = other._maxSize;
    }
    return (*this);
}

void Span::addNumber(int number)
{
    if (_numbers.size() >= _maxSize)
        throw VectorFullException();
    _numbers.push_back(number);
}

void Span::addRandNumber(unsigned int amount)
{
    if (_numbers.size() + amount > _maxSize)
        throw VectorFullException();
    for (unsigned int i = 0; i < amount; ++i)
        _numbers.push_back(std::rand());
}

unsigned int Span::shortestSpan() const
{
    if (_numbers.size() < 2)
        throw NumbersException();

    std::vector<int> copy(_numbers);
    std::sort(copy.begin(), copy.end());

    unsigned int shortest = std::numeric_limits<unsigned int>::max();
    for (std::vector<int>::const_iterator it = copy.begin(); it + 1 != copy.end(); ++it)
    {
        unsigned int current = static_cast<unsigned int>(static_cast<long>(*(it + 1)) - static_cast<long>(*it));
        if (current < shortest)
            shortest = current;
    }
    return (shortest);
}

unsigned int Span::longestSpan() const
{
    if (_numbers.size() < 2)
        throw NumbersException();

    int min = *std::min_element(_numbers.begin(), _numbers.end());
    int max = *std::max_element(_numbers.begin(), _numbers.end());

    return (static_cast<unsigned int>(static_cast<long>(max) - static_cast<long>(min)));
}

const char *Span::NumbersException::what() const throw()
{
    return ("Not enough numbers!");
}

const char *Span::VectorFullException::what() const throw()
{
    return ("Span is already full!");
}