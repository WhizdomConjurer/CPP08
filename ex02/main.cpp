/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/21 15:42:25 by reriebsc          #+#    #+#             */
/*   Updated: 2026/06/21 16:03:00 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mutantstack.hpp"
#include <iostream>
#include <list>

#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"

static void printTitle(const std::string &title, const std::string &color)
{
    std::cout << std::endl;
    std::cout << color << BOLD << "========== " << title << " ==========" << RESET << std::endl;
}

static void printCheck(const std::string &label, bool ok)
{
    std::cout << (ok ? GREEN "[OK] " : RED "[KO] ") << RESET;
    std::cout << label << std::endl;
}

template <typename Iterator>
static void printRange(Iterator begin, Iterator end)
{
    while (begin != end)
    {
        std::cout << *begin;
        ++begin;
        if (begin != end)
            std::cout << " ";
    }
    std::cout << std::endl;
}

static void subjectTest(void)
{
    printTitle("SUBJECT TEST", CYAN);

    MutantStack<int> mstack;
    mstack.push(5);
    mstack.push(17);

    std::cout << YELLOW << "top before pop: " << RESET << mstack.top() << std::endl;
    mstack.pop();
    std::cout << YELLOW << "size after pop: " << RESET << mstack.size() << std::endl;

    mstack.push(3);
    mstack.push(5);
    mstack.push(737);
    mstack.push(0);

    MutantStack<int>::iterator it = mstack.begin();
    MutantStack<int>::iterator ite = mstack.end();
    ++it;
    --it;

    std::cout << YELLOW << "iterator output: " << RESET;
    printRange(it, ite);

    std::stack<int> s(mstack);
    printCheck("MutantStack can be copied into std::stack", s.size() == mstack.size());
}

static void listComparisonTest(void)
{
    printTitle("LIST COMPARISON", BLUE);

    MutantStack<int> mstack;
    std::list<int> list;

    mstack.push(5);
    mstack.push(17);
    list.push_back(5);
    list.push_back(17);

    mstack.pop();
    list.pop_back();

    mstack.push(3);
    mstack.push(5);
    mstack.push(737);
    mstack.push(0);

    list.push_back(3);
    list.push_back(5);
    list.push_back(737);
    list.push_back(0);

    std::cout << MAGENTA << "MutantStack: " << RESET;
    printRange(mstack.begin(), mstack.end());
    std::cout << MAGENTA << "std::list:    " << RESET;
    printRange(list.begin(), list.end());

    MutantStack<int>::iterator msIt = mstack.begin();
    std::list<int>::iterator liIt = list.begin();
    bool same = true;

    while (msIt != mstack.end() && liIt != list.end())
    {
        if (*msIt != *liIt)
            same = false;
        ++msIt;
        ++liIt;
    }
    if (msIt != mstack.end() || liIt != list.end())
        same = false;
    printCheck("MutantStack iteration equals std::list iteration", same);
}

static void copyAndAssignmentTest(void)
{
    printTitle("COPY AND ASSIGNMENT", GREEN);

    MutantStack<int> original;
    original.push(10);
    original.push(20);
    original.push(30);

    MutantStack<int> copy(original);
    MutantStack<int> assigned;
    assigned = original;

    original.pop();
    original.push(99);

    std::cout << YELLOW << "original: " << RESET;
    printRange(original.begin(), original.end());
    std::cout << YELLOW << "copy:     " << RESET;
    printRange(copy.begin(), copy.end());
    std::cout << YELLOW << "assigned: " << RESET;
    printRange(assigned.begin(), assigned.end());

    printCheck("copy constructor keeps independent content", copy.top() == 30);
    printCheck("assignment operator keeps independent content", assigned.top() == 30);
}

static void reverseIteratorTest(void)
{
    printTitle("REVERSE ITERATOR", MAGENTA);

    MutantStack<int> mstack;
    mstack.push(1);
    mstack.push(2);
    mstack.push(3);
    mstack.push(4);

    std::cout << YELLOW << "normal:  " << RESET;
    printRange(mstack.begin(), mstack.end());
    std::cout << YELLOW << "reverse: " << RESET;
    printRange(mstack.rbegin(), mstack.rend());
}

int main(void)
{
    subjectTest();
    listComparisonTest();
    copyAndAssignmentTest();
    reverseIteratorTest();
    std::cout << std::endl << GREEN BOLD << "All tests finished." << RESET << std::endl;
    return (0);
}
