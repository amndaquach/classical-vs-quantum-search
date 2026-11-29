// abstract base class for all search algorithms
#ifndef SEARCH_ALGORITHM_H
#define SEARCH_ALGORITHM_H
#include <string>
#include <vector>
#include "search_result.h"

class SearchAlgorithm
{
private:
    std::string name; 

public:
    SearchAlgorithm(const std::string& n) // each search class passes the name up to here
    {
        name = n;
    }
    virtual ~SearchAlgorithm() // destructor
    {

    } 

    virtual SearchResult search(const std::vector<int>& data, int target) = 0; // each search class writes its own search()
    std::string getName() const {return name;}
};
#endif