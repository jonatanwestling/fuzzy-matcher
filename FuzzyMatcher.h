#ifndef FUZZY_MATCHER_H
#define FUZZY_MATCHER_H

#include <vector>
#include <string>
#include <stack>

class FuzzyMatcher
{
public:
	using iterator = std::vector<std::string>::iterator;
	FuzzyMatcher(std::vector<std::string> collection);
	void push(char c);
	void pop();
	size_t size() const;
	iterator begin();
	iterator end();

private:
	bool fuzzy_match(const std::string &pattern, const std::string &subject);
	void find_matches();
	void find_matches_push();
	std::vector<std::string> collection;
	std::vector<std::string> matches;
	std::string current_pattern;
	size_t current_index;

	std::stack<std::vector<std::string>> match_stack;
};

#endif // FUZZY_MATCHER_H