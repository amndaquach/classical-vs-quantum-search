// declares DataGenerator which makes datasets and chooses a target
// Owner: Savannah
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
    DataGenerator(); // constructor for random seed
    DataGenerator(unsigned int s); // constructor for chosen seed

    std::vector<int> generateUnsorted(int N); // vector of N integers in a random order
    int pickTarget(const std::vector<int>&data); // picks a target from the data
};
#endif