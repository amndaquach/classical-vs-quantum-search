#ifndef BINARY_SEARCH_H
#define BINARY_SEARCH_H
#include <vector>
#include "search_algorithm.h"

class BinarySearch : public SearchAlgorithm
{
private:
    int sortQueries; // amount of comparisons
public:
    BinarySearch() : SearchAlgorithm("Binary Search")
    {
        sortQueries = 0;
    }

    SearchResult search(const std::vector<int>& data, int target);

    int getSortQueries() const{return sortQueries; }
};
#endif