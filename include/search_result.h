// holds result of one search
// Owner: Savannah
#ifndef SEARCH_RESULT_H
#define SEARCH_RESULT_H

// every search() returns one of these
struct SearchResult
{
    int foundIndex = -1; // position of target (-1 if not found)
    int queries = 0; // comparisons or oracle queries
    int iterations = 0; // for Grover's search
    long long timeMicros = 0; // time it took to find target
    bool success = false; // if target was found
    double successProb = 0.0; // for Grover's search
};
#endif