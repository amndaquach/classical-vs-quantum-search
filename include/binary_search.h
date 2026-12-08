#ifndef BINARY_SEARCH_H
#define BINARY_SEARCH_H
#include <vector>
#include "search_algorithm.h"

class BinarySearch : public SearchAlgorithm
{
private:
    long long sortQueries; // amount of comparisons made while sorting
public:
    BinarySearch() : SearchAlgorithm("Binary Search")
    {
        sortQueries = 0;
    }

    SearchResult search(const std::vector<int>& data, int target);

    long long getSortQueries() const{return sortQueries; }
};
#endif