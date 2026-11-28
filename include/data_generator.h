#ifndef DATA_GENERATOR_H
#define DATA_GENERATOR_H
#include <random>
#include <vector>

class DataGenerator
{
private:
    std::mt19937 rng; // random number generator
    unsigned int seed; 

public:
    // create two constructors
    DataGenerator();
    DataGenerator(unsigned int s);

    std::vector<int> generateUnsorted(int N); // vector of N integers in a random order
    int pickTarget(const std::vector<int>&data); // picks a target from the data
};
#endif