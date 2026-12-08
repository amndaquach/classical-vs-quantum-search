// LinearSearch searches in order one by one
// Owner: Savannah
#ifndef LINEAR_SEARCH_H
#define LINEAR_SEARCH_H
#include <vector>
#include "search_algorithm.h"

class LinearSearch : public SearchAlgorithm
{
public:
    LinearSearch(): SearchAlgorithm("Linear Search") // passes the name
    {
        
    }
    SearchResult search(const std::vector<int>& data, int target); // compares each number one at a time
};
#endif