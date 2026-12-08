// Linear Search checks items one at a time
// Owner: Savannah
#include "linear_search.h"

SearchResult LinearSearch::search(const std::vector<int>& data, int target)
{
    SearchResult result; //start foundIndex = -1, queries = 0

    int n = data.size();
    for (int i = 0; i < n; i++)
    {
        result.queries++; // one comparison
        if (data[i] == target)
        {
            result.foundIndex = i;
            result.success = true;
            return result; // stops when target is found
        }
    }
    return result; // target is not in the list
}