/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PMergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: admin <admin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 12:47:10 by admin             #+#    #+#             */
/*   Updated: 2026/11/29 18:31:40 by admin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PMERGE_HPP
# define PMERGE_HPP

# include <string>
# include <utility>
# include <vector>

template <typename ContainerSuite, typename ContainerPair>
class PMergeMe
{
public:
	typedef ContainerSuite Suite;

	PMergeMe() {}
	PMergeMe(const std::vector<std::string>& numbers);
	PMergeMe(const PMergeMe& other) : _numbers(other._numbers), _time(other._time) {}
	PMergeMe& operator=(const PMergeMe& other) { _numbers = other._numbers; _time = other._time; return *this; }
	~PMergeMe() {}

	const Suite& getNumbers() const;
	double getTime() const;
	const Suite mySort();

private:
	// first = winner (bigger), second = loser (smaller)
	typedef std::pair<unsigned int, unsigned int> Pair;
	typedef ContainerPair Pairs;

	Suite _numbers;
	double _time;

	static Suite mergeInsert(const Suite& nums);
	static Pairs makePairs(const Suite& nums);
	static Suite winnersOf(const Pairs& pairs);
	static Pairs orderByChain(Pairs pairs, const Suite& chain);
	static std::vector<size_t> jacobsthalOrder(size_t count);
	static void insertPending(Suite& chain, const Pairs& pending);
	static void binaryInsert(Suite& chain, unsigned int value, size_t end);
};

# include "PMergeMe.tpp"

#endif
