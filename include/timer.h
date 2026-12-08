// stopwatch used to time one search call
// Owner: Amanda
#ifndef TIMER_H
#define TIMER_H
#include <chrono>

class Timer
{
private:
    std::chrono::steady_clock::time_point startTime;
    std::chrono::steady_clock::time_point endTime;

public:
    void start(); // T9/T10: begin timing
    void stop(); // T9/T10: end timing
    long long elapsedMicros() const; // T9/T10: time between start() and stop()
};
#endif
