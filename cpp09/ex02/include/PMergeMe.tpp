/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PMergeMe.tpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: admin <admin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 12:50:29 by admin             #+#    #+#             */
/*   Updated: 2026/11/29 18:33:59 by admin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <algorithm>
#include <sstream>
#include <ctime>
#include <cstdlib>
#include <cmath>
#include <stdexcept>

template <typename ContainerSuite, typename ContainerPair>
PMergeMe<ContainerSuite, ContainerPair>::PMergeMe(const std::vector<std::string>& numbers)
{
	for (size_t i = 0; i < numbers.size(); ++i)
	{
		char* end = NULL;
		errno = 0;
		double n = std::strtod(numbers[i].c_str(), &end);
		if (errno == ERANGE || *end || n < 0 || std::floor(n) != n)
			throw std::runtime_error("Error: corrupt numbers list");
		
		_numbers.push_back(n);
	}
}

template <typename ContainerSuite, typename ContainerPair>
const typename PMergeMe<ContainerSuite, ContainerPair>::Suite& PMergeMe<ContainerSuite, ContainerPair>::getNumbers() const
{
	return _numbers;
}

template <typename ContainerSuite, typename ContainerPair>
const typename PMergeMe<ContainerSuite, ContainerPair>::Suite PMergeMe<ContainerSuite, ContainerPair>::mySort()
{
	std::clock_t start = std::clock();
	Suite sorted = mergeInsert(_numbers);
	std::clock_t end = std::clock();
	_time = static_cast<double>(end - start) * 1000000.0 / CLOCKS_PER_SEC;
	return (sorted);
}

template <typename ContainerSuite, typename ContainerPair>
typename PMergeMe<ContainerSuite, ContainerPair>::Suite PMergeMe<ContainerSuite, ContainerPair>::mergeInsert(const Suite& nums)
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

template <typename ContainerSuite, typename ContainerPair>
typename PMergeMe<ContainerSuite, ContainerPair>::Pairs PMergeMe<ContainerSuite, ContainerPair>::makePairs(const Suite& nums)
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

template <typename ContainerSuite, typename ContainerPair>
typename PMergeMe<ContainerSuite, ContainerPair>::Suite PMergeMe<ContainerSuite, ContainerPair>::winnersOf(const Pairs& pairs)
{
	Suite winners;

	for (size_t i = 0; i < pairs.size(); ++i)
		winners.push_back(pairs[i].first);
	return winners;
}

template <typename ContainerSuite, typename ContainerPair>
typename PMergeMe<ContainerSuite, ContainerPair>::Pairs PMergeMe<ContainerSuite, ContainerPair>::orderByChain(Pairs pairs, const Suite& chain)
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
template <typename ContainerSuite, typename ContainerPair>
std::vector<size_t> PMergeMe<ContainerSuite, ContainerPair>::jacobsthalOrder(size_t count)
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

template <typename ContainerSuite, typename ContainerPair>
void PMergeMe<ContainerSuite, ContainerPair>::insertPending(Suite& chain, const Pairs& pending)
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
template <typename ContainerSuite, typename ContainerPair>
void PMergeMe<ContainerSuite, ContainerPair>::binaryInsert(Suite& chain, unsigned int value, size_t end)
{
	typename Suite::iterator pos = std::lower_bound(chain.begin(), chain.begin() + end, value);

	chain.insert(pos, value);
}

template <typename ContainerSuite, typename ContainerPair>
double PMergeMe<ContainerSuite, ContainerPair>::getTime() const
{
	return _time;
}
