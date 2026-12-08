// Creates a shuffled dataset and picks a target
// Owner: Savannah
#include "data_generator.h"

DataGenerator::DataGenerator() // default constructor (picks a random seed)
{
    std::random_device rnd;
    seed = rnd();
    rng.seed(seed);
}

DataGenerator::DataGenerator(unsigned int s) // constructor (w/ a chosen seed)
{
    seed = s;
    rng.seed(seed);
}

// returns the value in shuffled order
std::vector<int> DataGenerator::generateUnsorted(int N)
{
    if (N <= 0)
    {
        return std::vector<int>(); // returns empty list
    }
    
    //creates data (list of N numbers)
    std::vector<int> data(N);
    for (int i = 0; i < N; i++)
    {
        data[i] = i + 1;
    }

    // shuffles the numbers in the data
    for (int i = 0; i < N; i++)
    {
        int j = rng() % N; // picks a random position in the list
        int temp = data[i];
        data[i] = data[j];
        data[j] = temp;
    }
    return data;
}

// returns a random value from the data (-1 if empty)
int DataGenerator::pickTarget(const std::vector<int>& data)
{
    if (data.empty())
    {
        return -1;
    }

    int position = rng() % data.size(); // random position in the list
    return data[position]; // returns the value at that position
}