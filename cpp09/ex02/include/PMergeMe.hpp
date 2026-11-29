/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: admin <admin@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 12:47:10 by admin             #+#    #+#             */
/*   Updated: 2026/11/29 20:05:00 by admin            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PMERGEME_HPP
# define PMERGEME_HPP

# include <cstddef>
# include <list>
# include <string>
# include <utility>
# include <vector>

class PmergeMe
{
public:
	typedef std::vector<unsigned int> Suite;
	typedef std::list<unsigned int> List;

	PmergeMe();
	PmergeMe(const std::vector<std::string>& args);
	PmergeMe(const PmergeMe& other);
	PmergeMe& operator=(const PmergeMe& other);
	~PmergeMe();

	const Suite& getNumbers() const;
	double getTimeVector() const;
	double getTimeList() const;

	const Suite mySortVector();
	const List mySortList();

private:
	// first = winner (bigger), second = loser (smaller)
	typedef std::pair<unsigned int, unsigned int> Pair;
	typedef std::vector<Pair> Pairs;
	typedef std::list<Pair> PairList;

	std::vector<std::string> _args;
	Suite _numbers;
	List _numbersList;
	double _timeVector;
	double _timeList;

	// Shared: validates one argument (not tied to any container)
	static bool isInt(double num);
	static unsigned int parseNumber(const std::string& str);

	// std::vector version
	static Suite mergeInsert(const Suite& nums);
	static Pairs makePairs(const Suite& nums);
	static Suite winnersOf(const Pairs& pairs);
	static Pairs orderByChain(Pairs pairs, const Suite& chain);
	static std::vector<size_t> jacobsthalOrder(size_t count);
	static void insertPending(Suite& chain, const Pairs& pending);
	static void binaryInsert(Suite& chain, unsigned int value, size_t end);

	// std::list version
	static List mergeInsertList(const List& nums);
	static PairList makePairsList(const List& nums);
	static List winnersOfList(const PairList& pairs);
	static PairList orderByChainList(PairList pairs, const List& chain);
	static std::list<size_t> jacobsthalOrderList(size_t count);
	static void insertPendingList(List& chain, const PairList& pending);
	static void binaryInsertList(List& chain, unsigned int value, size_t end);
};

#endif
