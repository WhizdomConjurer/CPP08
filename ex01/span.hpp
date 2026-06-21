/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   span.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/21 13:58:18 by reriebsc          #+#    #+#             */
/*   Updated: 2026/06/21 15:34:06 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# ifndef SPAN_HPP
# define SPAN_HPP

# include <algorithm>
# include <cstdlib>
# include <ctime>
# include <exception>
# include <iterator>
# include <limits>
# include <vector>

#define RESET  "\033[0m"
#define BOLD   "\033[1m"
#define RED    "\033[31m"
#define GREEN  "\033[32m"
#define BLUE   "\033[34m"
#define PINK   "\033[35m"
#define YELLOW "\033[33m"
#define CYAN   "\033[36m"

class Span
{
public:
    Span(unsigned int N);
    Span(const Span &other);
    ~Span();

    Span &operator=(const Span &other);

    void addNumber(int number);
    void addRandNumber(unsigned int amount);

    template <typename Iterator>
    void addRange(Iterator begin, Iterator end)
    {
        unsigned int count = static_cast<unsigned int>(std::distance(begin, end));

        if (_numbers.size() + count > _maxSize)
            throw VectorFullException();
        _numbers.insert(_numbers.end(), begin, end);
    }

    unsigned int shortestSpan() const;
    unsigned int longestSpan() const;

    class NumbersException : public std::exception
    {
    public:
        virtual const char *what() const throw();
    };

    class VectorFullException : public std::exception
    {
    public:
        virtual const char *what() const throw();
    };

private:
    Span();

    std::vector<int> _numbers;
    unsigned int     _maxSize;
};

#endif