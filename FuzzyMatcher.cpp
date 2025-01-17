#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include "FuzzyMatcher.h"

FuzzyMatcher::FuzzyMatcher(std::vector<std::string> collection)
	: collection(std::move(collection))
{
	// cast all strings to lower case
	for (auto &item : this->collection)
	{
		std::transform(item.begin(), item.end(), item.begin(), tolower);
	}
}

void FuzzyMatcher::push(char c)
{
	this->current_pattern += std::tolower(c);

	if (this->current_pattern.size() > 1)
	{
		this->match_stack.push(this->matches);
		find_matches_push();
	}
	else
	{
		find_matches();
	}
}

void FuzzyMatcher::pop()
{

	// pop the element
	if (!this->current_pattern.empty())
	{
		this->current_pattern.pop_back();
		// already have matches dont need this call
		if (!match_stack.empty())
		{
			// read the element
			this->matches = this->match_stack.top();
			match_stack.pop();
		}
		else
		{
			find_matches();
		}
	}
}

bool FuzzyMatcher::fuzzy_match(const std::string &pattern, const std::string &subject)
{
	int index = 0;
	if (pattern.empty())
	{
		return false;
	}

	for (char c : subject)
	{
		if (c == pattern.at(index))
		{
			index++;
		}
		if (index == static_cast<int>(pattern.size()))
		{
			return true;
		}
	}
	return false;
}

void FuzzyMatcher::find_matches()
{
	// clear old matches
	this->matches.clear();
	for (std::string s : this->collection)
	{

		if (fuzzy_match(this->current_pattern, s))
		{
			this->matches.push_back(s);
		}
	}
}

void FuzzyMatcher::find_matches_push()
{
	for (auto it = this->matches.begin(); it != this->matches.end();)
	{
		// compare pattern with what the iterator is pointing at
		if (!fuzzy_match(this->current_pattern, *it))
		{
			// get next iterator after erease
			it = this->matches.erase(it);
		}
		else
		{
			// match move iterator
			it++;
		}
	}
}

size_t FuzzyMatcher::size() const
{
	return this->matches.size();
}

FuzzyMatcher::iterator FuzzyMatcher::begin()
{
	return matches.begin();
}

FuzzyMatcher::iterator FuzzyMatcher::end()
{
	return matches.end();
}