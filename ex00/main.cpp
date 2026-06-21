/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/21 13:36:02 by reriebsc          #+#    #+#             */
/*   Updated: 2026/06/21 15:33:47 by reriebsc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "easyfind.hpp"
#include <iostream>
#include <vector>
#include <list>
#include <deque>

template<typename T>
void	printContainer(T& container)
{
	typename T::iterator it;

	for (it = container.begin(); it != container.end(); ++it)
		std::cout << *it << " ";
	std::cout << std::endl;
}

template<typename T>
void	runTest(std::string name, T& container, int value)
{
	std::cout << BLUE << "\n[TEST] " << name << RESET << std::endl;
	std::cout << YELLOW << "Container: " << RESET;
	printContainer(container);
	std::cout << YELLOW << "Searching: " << RESET << value << std::endl;

	try
	{
		typename T::iterator result = easyfind(container, value);
		std::cout << GREEN << "[FOUND] " << RESET
				  << "value: " << *result << std::endl;
	}
	catch (const std::exception& e)
	{
		std::cout << RED << "[ERROR] " << RESET
				  << e.what() << std::endl;
	}
}

int main(void)
{
	std::cout << BOLD << PINK;
	std::cout << "==============================" << std::endl;
	std::cout << "        EASYFIND TESTS        " << std::endl;
	std::cout << "==============================" << RESET << std::endl;

	std::vector<int> vec;
	for (int i = 0; i < 10; ++i)
		vec.push_back(i);

	std::list<int> lst;
	lst.push_back(42);
	lst.push_back(21);
	lst.push_back(42);
	lst.push_back(7);

	std::deque<int> deq;
	deq.push_back(-5);
	deq.push_back(0);
	deq.push_back(15);
	deq.push_back(30);

	std::vector<int> empty;

	runTest("vector - existing value", vec, 5);
	runTest("vector - missing value", vec, 99);
	runTest("list - duplicate value", lst, 42);
	runTest("deque - negative value", deq, -5);
	runTest("empty vector", empty, 1);

	std::cout << GREEN << "\nAll tests finished." << RESET << std::endl;
	return 0;
}
