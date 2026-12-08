// breadth-first search (T4)
// Owner: Amanda
#include "breadth_first_search.h"
#include <chrono>
#include <queue>

// T4: BFS from the root (index 0), one comparison per node dequeued
SearchResult BreadthFirstSearch::search(const std::vector<int>& data, int target)
{
    SearchResult result; // starts with foundIndex = -1, queries = 0
    nodesVisited = 0;

    auto start = std::chrono::steady_clock::now();

    int n = data.size();
    std::queue<int> frontier; // indexes of nodes waiting to be visited
    if (n > 0)
    {
        frontier.push(0); // root of the tree
    }

    while (!frontier.empty())
    {
        int node = frontier.front();
        frontier.pop();
        nodesVisited++;

        result.queries++; // one comparison
        if (data[node] == target)
        {
            result.foundIndex = node;
            result.success = true;
            break; // stop at the first match
        }

        int left = 2 * node + 1;
        int right = 2 * node + 2;
        if (left < n)
        {
            frontier.push(left);
        }
        if (right < n)
        {
            frontier.push(right);
        }
    }

    auto end = std::chrono::steady_clock::now();
    result.timeMicros = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
    return result;
}
