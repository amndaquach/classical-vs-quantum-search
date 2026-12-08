// abstract base class for all search algorithms
// Owner: Savannah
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
    virtual ~SearchAlgorithm() // destructor (virtual is used so objects are destroyed correctly)
    {

    } 

    virtual SearchResult search(const std::vector<int>& data, int target) = 0; // each search class writes its own search()
    std::string getName() const {return name;} //shows name in output
};
#endif