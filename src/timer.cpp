// stopwatch used to time one search call
// Owner: Amanda
#include "timer.h"

// T9/T10: record the start time
void Timer::start()
{
    startTime = std::chrono::steady_clock::now();
    endTime = startTime;
}

// T9/T10: record the end time
void Timer::stop()
{
    endTime = std::chrono::steady_clock::now();
}

// T9/T10: microseconds between start() and stop()
long long Timer::elapsedMicros() const
{
    return std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTime).count();
}
