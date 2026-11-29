/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: admin <admin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 12:50:29 by admin             #+#    #+#             */
/*   Updated: 2026/11/29 20:05:00 by admin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <algorithm>
#include <cerrno>
#include <ctime>
#include <iterator>
#include <limits>
#include <cstdlib>
#include <cmath>
#include <stdexcept>
#include "PmergeMe.hpp"

/* ************************************************************************** */
/*                          Orthodox Canonical Form                           */
/* ************************************************************************** */

PmergeMe::PmergeMe() : _timeVector(0), _timeList(0) {}

PmergeMe::PmergeMe(const std::vector<std::string>& args)
	: _args(args), _timeVector(0), _timeList(0) {}

PmergeMe::PmergeMe(const PmergeMe& other)
	: _args(other._args), _numbers(other._numbers), _numbersList(other._numbersList),
	  _timeVector(other._timeVector), _timeList(other._timeList) {}

PmergeMe& PmergeMe::operator=(const PmergeMe& other)
{
	_args = other._args;
	_numbers = other._numbers;
	_numbersList = other._numbersList;
	_timeVector = other._timeVector;
	_timeList = other._timeList;
	return *this;
}

PmergeMe::~PmergeMe() {}

/* ************************************************************************** */
/*                                  Getters                                   */
/* ************************************************************************** */

const PmergeMe::Suite& PmergeMe::getNumbers() const
{
	return _numbers;
}

double PmergeMe::getTimeVector() const
{
	return _timeVector;
}

double PmergeMe::getTimeList() const
{
	return _timeList;
}

/* ************************************************************************** */
/*                     Parsing (shared by both containers)                    */
/* ************************************************************************** */

bool PmergeMe::isInt(double num)
{
	if (num > std::numeric_limits<int>::max())
		return false;
	return true;
}

unsigned int PmergeMe::parseNumber(const std::string& str)
{
	char* end = NULL;
	errno = 0;
	if (str.empty())
		throw std::runtime_error("Error: corrupt numbers list");
	double n = std::strtod(str.c_str(), &end);
	if (errno == ERANGE || *end || n < 0 || std::floor(n) != n || !isInt(n))
		throw std::runtime_error("Error: corrupt numbers list");
	return static_cast<unsigned int>(n);
}

/* ************************************************************************** */
/*                              std::vector version                           */
/* ************************************************************************** */

const PmergeMe::Suite PmergeMe::mySortVector()
{
	std::clock_t start = std::clock();

	_numbers.clear();
	for (size_t i = 0; i < _args.size(); ++i)
		_numbers.push_back(parseNumber(_args[i]));
	Suite sorted = mergeInsert(_numbers);

	std::clock_t end = std::clock();
	_timeVector = static_cast<double>(end - start) * 1000000.0 / CLOCKS_PER_SEC;
	return (sorted);
}

PmergeMe::Suite PmergeMe::mergeInsert(const Suite& nums)
{
	if (nums.size() < 2)
		return nums;

	// Steps 1-2: pair up, bigger number first in each pair
	Pairs pairs = makePairs(nums);

	// Step 3: sort the winners with this same algorithm
	Suite chain = mergeInsert(winnersOf(pairs));

	// Step 4: pending losers, in the same order as their winners in the chain
	Pairs pending = orderByChain(pairs, chain);

	// Step 5: the loser of the smallest winner goes in front for free
	chain.insert(chain.begin(), pending[0].second);
	pending.erase(pending.begin());

	// Steps 6-7: insert the other losers in Jacobsthal order, each with a binary search
	insertPending(chain, pending);

	// Step 8: the leftover goes in last, searched over the whole chain
	if (nums.size() % 2 != 0)
		binaryInsert(chain, nums.back(), chain.size());

	return chain;
}

PmergeMe::Pairs PmergeMe::makePairs(const Suite& nums)
{
	Pairs pairs;

	for (size_t i = 0; i + 1 < nums.size(); i += 2)
	{
		if (nums[i] > nums[i + 1])
			pairs.push_back(std::make_pair(nums[i], nums[i + 1]));
		else
			pairs.push_back(std::make_pair(nums[i + 1], nums[i]));
	}
	return pairs;
}

PmergeMe::Suite PmergeMe::winnersOf(const Pairs& pairs)
{
	Suite winners;

	for (size_t i = 0; i < pairs.size(); ++i)
		winners.push_back(pairs[i].first);
	return winners;
}

PmergeMe::Pairs PmergeMe::orderByChain(Pairs pairs, const Suite& chain)
{
	Pairs ordered;

	for (size_t c = 0; c < chain.size(); ++c)
	{
		for (size_t p = 0; p < pairs.size(); ++p)
		{
			if (pairs[p].first == chain[c])
			{
				ordered.push_back(pairs[p]);
				pairs.erase(pairs.begin() + p);
				break;
			}
		}
	}
	return ordered;
}

// Pairs are numbered from 1 in chain order. Pair 1 is already inserted (step 5).
// Insertion order: 3 2, 5 4, 11 10 9 8 7 6, 21 ... 12, ...
// (each group starts at the next Jacobsthal number and counts down to the previous one)
// Pair number k is stored in pending[k - 2], so that's what gets pushed.
std::vector<size_t> PmergeMe::jacobsthalOrder(size_t count)
{
	std::vector<size_t> order;
	size_t prev = 1;
	size_t curr = 3;
	size_t lastPair = count + 1;

	while (order.size() < count)
	{
		size_t top = std::min(curr, lastPair);

		for (size_t k = top; k > prev; --k)
			order.push_back(k - 2);

		size_t next = curr + 2 * prev;
		prev = curr;
		curr = next;
	}
	return order;
}

void PmergeMe::insertPending(Suite& chain, const Pairs& pending)
{
	std::vector<size_t> order = jacobsthalOrder(pending.size());

	for (size_t n = 0; n < order.size(); ++n)
	{
		size_t p = order[n];
		// After step 5, the winner of pending[p] sat at index p + 2.
		// Each of the n insertions done since then moved it right by at most one.
		size_t winnerPos = p + 2 + n;

		binaryInsert(chain, pending[p].second, winnerPos);
	}
}

// Binary search for value's place among chain[0 .. end), then insert it there.
void PmergeMe::binaryInsert(Suite& chain, unsigned int value, size_t end)
{
	Suite::iterator pos = std::lower_bound(chain.begin(), chain.begin() + end, value);

	chain.insert(pos, value);
}

/* ************************************************************************** */
/*                               std::list version                            */
/* ************************************************************************** */

const PmergeMe::List PmergeMe::mySortList()
{
	std::clock_t start = std::clock();

	_numbersList.clear();
	for (size_t i = 0; i < _args.size(); ++i)
		_numbersList.push_back(parseNumber(_args[i]));
	List sorted = mergeInsertList(_numbersList);

	std::clock_t end = std::clock();
	_timeList = static_cast<double>(end - start) * 1000000.0 / CLOCKS_PER_SEC;
	return (sorted);
}

PmergeMe::List PmergeMe::mergeInsertList(const List& nums)
{
	if (nums.size() < 2)
		return nums;

	// Steps 1-2: pair up, bigger number first in each pair
	PairList pairs = makePairsList(nums);

	// Step 3: sort the winners with this same algorithm
	List chain = mergeInsertList(winnersOfList(pairs));

	// Step 4: pending losers, in the same order as their winners in the chain
	PairList pending = orderByChainList(pairs, chain);

	// Step 5: the loser of the smallest winner goes in front for free
	chain.push_front(pending.front().second);
	pending.pop_front();

	// Steps 6-7: insert the other losers in Jacobsthal order, each with a binary search
	insertPendingList(chain, pending);

	// Step 8: the leftover goes in last, searched over the whole chain
	if (nums.size() % 2 != 0)
		binaryInsertList(chain, nums.back(), chain.size());

	return chain;
}

PmergeMe::PairList PmergeMe::makePairsList(const List& nums)
{
	PairList pairs;
	List::const_iterator it = nums.begin();

	while (it != nums.end())
	{
		unsigned int first = *it;
		++it;
		if (it == nums.end())		// odd count: the leftover is handled in step 8
			break;
		unsigned int second = *it;
		++it;

		if (first > second)
			pairs.push_back(std::make_pair(first, second));
		else
			pairs.push_back(std::make_pair(second, first));
	}
	return pairs;
}

PmergeMe::List PmergeMe::winnersOfList(const PairList& pairs)
{
	List winners;

	for (PairList::const_iterator it = pairs.begin(); it != pairs.end(); ++it)
		winners.push_back(it->first);
	return winners;
}

PmergeMe::PairList PmergeMe::orderByChainList(PairList pairs, const List& chain)
{
	PairList ordered;

	for (List::const_iterator c = chain.begin(); c != chain.end(); ++c)
	{
		for (PairList::iterator p = pairs.begin(); p != pairs.end(); ++p)
		{
			if (p->first == *c)
			{
				ordered.push_back(*p);
				pairs.erase(p);
				break;
			}
		}
	}
	return ordered;
}

// Same order as jacobsthalOrder(), stored in a std::list.
std::list<size_t> PmergeMe::jacobsthalOrderList(size_t count)
{
	std::list<size_t> order;
	size_t prev = 1;
	size_t curr = 3;
	size_t lastPair = count + 1;

	while (order.size() < count)
	{
		size_t top = std::min(curr, lastPair);

		for (size_t k = top; k > prev; --k)
			order.push_back(k - 2);

		size_t next = curr + 2 * prev;
		prev = curr;
		curr = next;
	}
	return order;
}

void PmergeMe::insertPendingList(List& chain, const PairList& pending)
{
	std::list<size_t> order = jacobsthalOrderList(pending.size());
	size_t n = 0;

	for (std::list<size_t>::const_iterator it = order.begin(); it != order.end(); ++it, ++n)
	{
		size_t p = *it;
		// A list has no [] : walk from the front to reach pending[p].
		PairList::const_iterator pair = pending.begin();
		std::advance(pair, p);

		// Same bound as the vector version.
		size_t winnerPos = p + 2 + n;

		binaryInsertList(chain, pair->second, winnerPos);
	}
}

// Binary search for value's place among the first `end` elements, then insert it there.
void PmergeMe::binaryInsertList(List& chain, unsigned int value, size_t end)
{
	List::iterator last = chain.begin();
	std::advance(last, end);

	List::iterator pos = std::lower_bound(chain.begin(), last, value);

	chain.insert(pos, value);
}
