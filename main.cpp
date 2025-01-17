#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <fstream>
#include "FuzzyMatcher.h"
#include "timer.h"

bool fuzzy_match(const std::string &pattern, const std::string &subject)
{
	int index = 0;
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

int main()
{
	Timer timer;

	std::vector<std::string> collection = {"Valeria Barnett Mcdaniel", "Kian Bennett Mcdaniel", "Cora Bray Crawford", "Abraham Cordova Todd",
										   "Liam Johnson", "Emma Williams", "Olivia Brown", "Noah Jones", "Isabella Garcia",
										   "Ethan Martinez", "Ava Rodriguez", "Mason Davis", "Sophia Hernandez", "Jacob Lopez",
										   "Mia Gonzalez", "Michael Wilson", "Charlotte Anderson", "James Thomas",
										   "Amelia Taylor", "Benjamin Lee", "Harper Walker", "Lucas Hall", "Nora Murphy",
										   "Evelyn Young", "Alexander Allen", "Ella King", "Daniel Scott", "Grace Adams",
										   "Henry Baker", "Chloe Nelson", "Jack Carter", "Lily Mitchell", "Sebastian Perez",
										   "Aria Roberts", "Aiden Evans", "Zoe Turner", "Matthew Collins", "Jonatan Westling"};

	FuzzyMatcher fuzzyMatcher(collection);

	std::string text = "";
	std::cout << "\033[H\033[2J" << std::endl;
	std::string pattern = "";
	std::cout << "Enter \"help\" for help." << std::endl;
	while (true)
	{
		std::cout << "Enter char (or press Enter to exit): ";
		std::getline(std::cin, text);
		if (text.empty())
		{
			std::cout << "\033[H\033[2J" << std::endl;
			break;
		}
		else if (text == "help")
		{
			std::cout << "Enter a char to add to the pattern" << std::endl;
			std::cout << "Enter \"pop\" to remove last char of pattern" << std::endl;
			std::cout << "Enter \"bench\" to run benchmark" << std::endl;
			std::cout << "Enter Enter to exit" << std::endl << std::endl;
		}
		else if(text == "pop")
		{
			if(!pattern.empty())
			{
				fuzzyMatcher.pop();
				pattern.pop_back();
				std::cout << "Current pattern: " << pattern << std::endl;
				std::cout << "Matches: " << std::endl;
				for (auto it = fuzzyMatcher.begin(); it != fuzzyMatcher.end(); it++)
				{
					std::cout << *it << std::endl;
				}
			}
			else
			{
				std::cout << "Pattern is empty" << std::endl;
			}
		}
		else if (text == "bench")
		{
			//clear pattern
			while(!pattern.empty())
			{
				fuzzyMatcher.pop();
				pattern.pop_back();
			}
			std::string test_name = "Jonatan Westling";
			std::vector<double> means(test_name.size(), 0.0);
			std::vector<double> std_devs(test_name.size(), 0.0);
			std::vector<std::vector<double>> times(test_name.size(), std::vector<double>(100, 0.0));
			// system warmup
			for (int i = 0; i < 1000; i++)
			{
				timer.restart();
				fuzzyMatcher.push('a');
				fuzzyMatcher.push('b');
				fuzzyMatcher.pop();
			}
			// clear pattern
			for (int i = 0; i < 1000; i++)
			{
				timer.restart();
				fuzzyMatcher.pop();
			}
			std::cout << "System warmup complete" << std::endl;
			// run tests

			for (int i = 0; i < static_cast<int>(test_name.size()); i++)
			{
				for (int j = 0; j < 100; j++)
				{
					timer.restart();
					fuzzyMatcher.push(test_name[i]);
					times[i][j] = timer.elapsed();
					if (j != 99)
					{
						fuzzyMatcher.pop();
					}
				}

				double sum = 0.0;
				double mean = 0.0;
				double variance = 0.0;
				// calculate mean
				for (double t : times[i])
				{
					sum += t;
				}
				mean = sum / times[i].size();
				means[i] = mean;

				sum = 0.0;
				// calculate variance
				for (double t : times[i])
				{
					sum += (t - mean) * (t - mean);
				}
				variance = sum / times[i].size();
				std_devs[i] = std::sqrt(variance);
			}
			//clear pattern
			int size = test_name.size();
			for (int i = 0; i < size; i++)
			{
				fuzzyMatcher.pop();
			}
			// save data to csv so we can plot in matlab
			std::ofstream outfile("push3.csv");
			outfile << "Character,Mean Time,Standard Deviation\n";
			for (size_t i = 0; i < test_name.size(); i++)
			{
				outfile << test_name[i] << "," << means[i] << "," << std_devs[i] << "\n";
			}
			outfile.close();
			std::cout << "Benchmark complete" << std::endl;
		}
		else if(text.size() == 1)
		{
			fuzzyMatcher.push(text[0]);
			pattern += text[0];
			std::cout << "Current pattern: " << pattern << std::endl;
			std::cout << "Matches: " << std::endl;
			for (auto it = fuzzyMatcher.begin(); it != fuzzyMatcher.end(); it++)
			{
				std::cout << *it << std::endl;
			}
		}
		else
		{
			std::cout << "Invalid input, enter a char" << std::endl;
		}

		
	}

	

	return 0;
}
