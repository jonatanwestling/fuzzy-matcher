#ifndef TIMER_H
#define TIMER_H

#include <chrono>
#include <cstdint>

class Timer
{
	std::uint64_t start_;

public:
	Timer();
	void restart();
	double elapsed() const;

private:
	static std::uint64_t make_timestamp();
};

#endif // TIMER_H
