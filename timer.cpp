#include "timer.h"

Timer::Timer() : start_(make_timestamp()) {}

void Timer::restart()
{
	start_ = make_timestamp();
}

double Timer::elapsed() const
{
	return double(make_timestamp() - start_) * 1e-9;
}

std::uint64_t Timer::make_timestamp()
{
	return std::chrono::high_resolution_clock::now().time_since_epoch().count();
}
