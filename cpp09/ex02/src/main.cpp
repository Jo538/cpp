/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: admin <admin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 12:54:28 by admin             #+#    #+#             */
/*   Updated: 2026/11/29 13:06:39 by admin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <string>
#include <exception>
#include "PMergeMe.hpp"

static void print(const PMergeMe& obj, const PMergeMe::Suite& sorted)
{
	const PMergeMe::Suite& raw_chain = obj.getNumbers();
	std::cout << "Before: ";

	for (size_t i = 0; i < raw_chain.size(); ++i)
		std::cout << raw_chain[i] << " ";
	std::cout << "\n";

	std::cout << "After: ";
	for (size_t i = 0; i < sorted.size(); ++i)
		std::cout << sorted[i] << " ";
	std::cout << std::endl;

	std::cout << "Time to process a range of " << raw_chain.size() << " elements with std::vector : "
	          << obj.getTime() << " us" << std::endl;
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
		PMergeMe suite(numbers);
		PMergeMe::Suite sorted = suite.mySort();
		print(suite, sorted);		
	}
	catch (std::exception& e)
	{
		std::cerr << e.what() << std::endl;
	}

	return 0;
}