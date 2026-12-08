// BinarySearch sorts a copy of the data before searching
// Owner: Savannah
#ifndef BINARY_SEARCH_H
#define BINARY_SEARCH_H
#include <vector>
#include "search_algorithm.h"

class BinarySearch : public SearchAlgorithm
{
private:
    long long sortQueries; // amount of comparisons made while sorting
public:
    // sets the name and counter starts at 0
    BinarySearch() : SearchAlgorithm("Binary Search")
    {
        sortQueries = 0;
    }

    SearchResult search(const std::vector<int>& data, int target); // sorts a copy and then binary search it

    long long getSortQueries() const{return sortQueries; } // how many comparisons spent sorting
};
#endif