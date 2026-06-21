/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/21 14:00:56 by reriebsc          #+#    #+#             */
/*   Updated: 2026/06/21 15:33:52 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "span.hpp"
#include <deque>
#include <iostream>
#include <list>
#include <vector>

static void printHeader(const std::string &title)
{
    std::cout << std::endl;
    std::cout << BOLD << BLUE << "========================================" << RESET << std::endl;
    std::cout << BOLD << PINK << title << RESET << std::endl;
    std::cout << BOLD << BLUE << "========================================" << RESET << std::endl;
}

static void printOk(const std::string &msg)
{
    std::cout << GREEN << "[OK] " << RESET << msg << std::endl;
}

static void printFail(const std::string &msg)
{
    std::cout << RED << "[FAIL] " << RESET << msg << std::endl;
}

static void expectEqual(const std::string &name, unsigned int got, unsigned int expected)
{
    if (got == expected)
        printOk(name + " => " + static_cast<std::string>("passed"));
    else
    {
        std::cout << RED << "[FAIL] " << RESET << name
                  << " expected " << expected << " but got " << got << std::endl;
    }
}

static void subjectTest(void)
{
    printHeader("SUBJECT TEST");

    Span sp(5);
    sp.addNumber(6);
    sp.addNumber(3);
    sp.addNumber(17);
    sp.addNumber(9);
    sp.addNumber(11);

    std::cout << CYAN << "shortestSpan: " << RESET << sp.shortestSpan() << std::endl;
    std::cout << CYAN << "longestSpan : " << RESET << sp.longestSpan() << std::endl;

    expectEqual("Subject shortestSpan", sp.shortestSpan(), 2);
    expectEqual("Subject longestSpan", sp.longestSpan(), 14);
}

static void exceptionTests(void)
{
    printHeader("EXCEPTION TESTS");

    try
    {
        Span empty(5);
        empty.shortestSpan();
        printFail("Empty Span should throw");
    }
    catch (const std::exception &e)
    {
        std::cout << GREEN << "[OK] " << RESET << "Empty Span throws: " << e.what() << std::endl;
    }

    try
    {
        Span one(5);
        one.addNumber(42);
        one.longestSpan();
        printFail("One number should throw");
    }
    catch (const std::exception &e)
    {
        std::cout << GREEN << "[OK] " << RESET << "One number throws: " << e.what() << std::endl;
    }

    try
    {
        Span full(2);
        full.addNumber(1);
        full.addNumber(2);
        full.addNumber(3);
        printFail("Full Span should throw");
    }
    catch (const std::exception &e)
    {
        std::cout << GREEN << "[OK] " << RESET << "Full Span throws: " << e.what() << std::endl;
    }
}

static void negativeAndDuplicateTests(void)
{
    printHeader("NEGATIVE + DUPLICATE TESTS");

    Span negative(5);
    negative.addNumber(-10);
    negative.addNumber(-4);
    negative.addNumber(0);
    negative.addNumber(7);
    negative.addNumber(20);

    expectEqual("Negative shortestSpan", negative.shortestSpan(), 4);
    expectEqual("Negative longestSpan", negative.longestSpan(), 30);

    Span duplicate(4);
    duplicate.addNumber(10);
    duplicate.addNumber(5);
    duplicate.addNumber(10);
    duplicate.addNumber(100);

    expectEqual("Duplicate shortestSpan", duplicate.shortestSpan(), 0);
    expectEqual("Duplicate longestSpan", duplicate.longestSpan(), 95);
}

static void rangeTests(void)
{
    printHeader("RANGE ITERATOR TESTS");

    std::vector<int> values;
    values.push_back(100);
    values.push_back(50);
    values.push_back(70);
    values.push_back(71);
    values.push_back(5);

    Span sp(5);
    sp.addRange(values.begin(), values.end());

    expectEqual("Vector range shortestSpan", sp.shortestSpan(), 1);
    expectEqual("Vector range longestSpan", sp.longestSpan(), 95);

    try
    {
        std::list<int> extra;
        extra.push_back(1);
        extra.push_back(2);
        sp.addRange(extra.begin(), extra.end());
        printFail("Range overflow should throw");
    }
    catch (const std::exception &e)
    {
        std::cout << GREEN << "[OK] " << RESET << "Range overflow throws: " << e.what() << std::endl;
    }
}

static void bigTest(void)
{
    printHeader("10,000 NUMBER TEST");

    std::vector<int> values;
    for (int i = 0; i < 10000; ++i)
        values.push_back(i * 2);

    Span sp(10000);
    sp.addRange(values.begin(), values.end());

    expectEqual("10,000 shortestSpan", sp.shortestSpan(), 2);
    expectEqual("10,000 longestSpan", sp.longestSpan(), 19998);
}

int main(void)
{
    std::srand(static_cast<unsigned int>(std::time(NULL)));

    subjectTest();
    exceptionTests();
    negativeAndDuplicateTests();
    rangeTests();
    bigTest();

    std::cout << std::endl << BOLD << GREEN << "All tests finished." << RESET << std::endl;
    return (0);
}
