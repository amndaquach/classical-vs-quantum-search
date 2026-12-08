// depth-first search over the dataset stored as an implicit binary tree
// Owner: Amanda
#ifndef DEPTH_FIRST_SEARCH_H
#define DEPTH_FIRST_SEARCH_H
#include <vector>
#include "search_algorithm.h"

class DepthFirstSearch : public SearchAlgorithm
{
private:
    int nodesVisited; // nodes taken off the stack (including the one that matched)
    int maxDepth; // deepest level reached during the search (root = 0)

public:
    DepthFirstSearch() : SearchAlgorithm("Depth-First Search")
    {
        nodesVisited = 0;
        maxDepth = 0;
    }

    // T5: pre-order walk using a stack; node i has children 2i+1 and 2i+2
    SearchResult search(const std::vector<int>& data, int target);

    int getNodesVisited() const {return nodesVisited;}
    int getMaxDepth() const {return maxDepth;}
};
#endif
