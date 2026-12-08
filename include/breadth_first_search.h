// breadth-first search over the dataset stored as an implicit binary tree
// Owner: Amanda
#ifndef BREADTH_FIRST_SEARCH_H
#define BREADTH_FIRST_SEARCH_H
#include <vector>
#include "search_algorithm.h"

class BreadthFirstSearch : public SearchAlgorithm
{
private:
    int nodesVisited; // nodes taken off the queue (including the one that matched)

public:
    BreadthFirstSearch() : SearchAlgorithm("Breadth-First Search")
    {
        nodesVisited = 0;
    }

    // T4: visit the tree level by level using a queue; node i has children 2i+1 and 2i+2
    SearchResult search(const std::vector<int>& data, int target);

    int getNodesVisited() const {return nodesVisited;}
};
#endif
