/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: admin <admin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 12:54:28 by admin             #+#    #+#             */
/*   Updated: 2026/11/29 20:11:27 by admin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <string>
#include <exception>
#include <vector>
#include <list>
#include "PmergeMe.hpp"

static void print(const PmergeMe& obj, const PmergeMe::Suite& sorted)
{
	const PmergeMe::Suite& raw_chain = obj.getNumbers();
	std::cout << "Before: ";

	for (size_t i = 0; i < raw_chain.size(); ++i)
		std::cout << raw_chain[i] << " ";
	std::cout << "\n";

	std::cout << "After: ";
	for (size_t i = 0; i < sorted.size(); ++i)
		std::cout << sorted[i] << " ";
	std::cout << std::endl;

	std::cout << "Time to process a range of " << raw_chain.size() << " elements with std::vector : "
	          << obj.getTimeVector() << " us" << std::endl;

	std::cout << "Time to process a range of " << raw_chain.size() << " elements with std::list   : "
	          << obj.getTimeList() << " us" << std::endl;
}

int main(int argc, char** argv)
{
	if (argc < 2)
	{
		std::cerr << "Error: Incorrect number of arguments" << std::endl;
		return 1;
	}
	
	std::vector<std::string> numbers;
	
	for (int i = 1; i < argc; ++i)
		numbers.push_back(argv[i]);
	
	try 
	{
		PmergeMe suite(numbers);
		PmergeMe::Suite sortedVector = suite.mySortVector();
		PmergeMe::List sortedList = suite.mySortList();

		print(suite, sortedVector);
	}
	catch (std::exception& e)
	{
		std::cerr << e.what() << std::endl;
	}

	return 0;
}
