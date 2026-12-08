// Binary Search: sorts copy of the data, halves the range to find target
// Owner: Savannah
#include "binary_search.h"

SearchResult BinarySearch::search(const std::vector<int>& data, int target)
{
    SearchResult result;
    sortQueries = 0;

    std::vector<int> sorted = data;
    int n = sorted.size();

    for (int i = 1; i < n; i++) // sorts the copy first
    {
        int current = sorted[i];
        int j = i -1;

        while (j >= 0)
        {
            sortQueries++;
            if (sorted[j] > current)
            {
                sorted[j+1] = sorted[j]; // shift the larger value to the right
                j--;
            }
            else
            {
                break;
            }
        }
        sorted[j+1] = current;
    }


    // searches the sorted copy
    int min = 0;
    int max = n - 1;

    while (min <= max)
    {
        int mid = min + ((max - min) / 2);
        result.queries++;

        if (sorted[mid] == target)
        {
            result.foundIndex = mid;
            result.success = true;
            return result;
        }
        else if (sorted[mid] < target)
        {
            min = mid + 1; // target is in the right half
        }
        else
        {
            max = mid - 1; // target is in the left half
        }
    }
    return result;
}