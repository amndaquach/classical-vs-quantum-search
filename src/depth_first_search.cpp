// depth-first search (T5)
// Owner: Amanda
#include "depth_first_search.h"
#include <chrono>
#include <stack>
#include <utility>

// T5: DFS from the root (index 0), one comparison per node popped
SearchResult DepthFirstSearch::search(const std::vector<int>& data, int target)
{
    SearchResult result; // starts with foundIndex = -1, queries = 0
    nodesVisited = 0;
    maxDepth = 0;

    auto start = std::chrono::steady_clock::now();

    int n = data.size();
    std::stack<std::pair<int, int>> frontier; // (node index, depth) waiting to be visited
    if (n > 0)
    {
        frontier.push({0, 0}); // root of the tree
    }

    while (!frontier.empty())
    {
        int node = frontier.top().first;
        int depth = frontier.top().second;
        frontier.pop();
        nodesVisited++;
        if (depth > maxDepth)
        {
            maxDepth = depth;
        }

        result.queries++; // one comparison
        if (data[node] == target)
        {
            result.foundIndex = node;
            result.success = true;
            break; // stop at the first match
        }

        // push right first so the left child is visited first (pre-order)
        int left = 2 * node + 1;
        int right = 2 * node + 2;
        if (right < n)
        {
            frontier.push({right, depth + 1});
        }
        if (left < n)
        {
            frontier.push({left, depth + 1});
        }
    }

    auto end = std::chrono::steady_clock::now();
    result.timeMicros = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
    return result;
}
