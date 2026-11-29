/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: admin <admin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 12:54:28 by admin             #+#    #+#             */
/*   Updated: 2026/11/29 18:43:47 by admin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <string>
#include <exception>
#include <vector>
#include <deque>
#include "PMergeMe.hpp"

template <typename SortVector, typename SortDeque>
static void print(const SortVector& objVector, const SortDeque& objDeque, const typename SortVector::Suite& sorted)
{
	const typename SortVector::Suite& raw_chain = objVector.getNumbers();
	std::cout << "Before: ";

	for (size_t i = 0; i < raw_chain.size(); ++i)
		std::cout << raw_chain[i] << " ";
	std::cout << "\n";

	std::cout << "After: ";
	for (size_t i = 0; i < sorted.size(); ++i)
		std::cout << sorted[i] << " ";
	std::cout << std::endl;

	std::cout << "Time to process a range of " << raw_chain.size() << " elements with std::vector : "
	          << objVector.getTime() << " us" << std::endl;

	std::cout << "Time to process a range of " << raw_chain.size() << " elements with std::deque : "
	          << objDeque.getTime() << " us" << std::endl;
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
		PMergeMe<std::vector<unsigned int>, std::vector<std::pair<unsigned int, unsigned int> > > suiteVector(numbers);
		PMergeMe<std::vector<unsigned int>, std::vector<std::pair<unsigned int, unsigned int> > >::Suite sortedVector = suiteVector.mySort();

		PMergeMe<std::deque<unsigned int>, std::deque<std::pair<unsigned int, unsigned int> > > suiteDeque(numbers);
		PMergeMe<std::deque<unsigned int>, std::deque<std::pair<unsigned int, unsigned int> > >::Suite sortedDeque = suiteDeque.mySort();
		
		print(suiteVector, suiteDeque, sortedVector);		
	}
	catch (std::exception& e)
	{
		std::cerr << e.what() << std::endl;
	}

	return 0;
}