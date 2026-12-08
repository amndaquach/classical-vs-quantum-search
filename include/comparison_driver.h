// runs every search algorithm on the same data and collects the results in a table
// Owner: Savannah and Amanda
#ifndef COMPARISON_DRIVER_H
#define COMPARISON_DRIVER_H
#include <memory>
#include <string>
#include <vector>
#include "search_algorithm.h"

// one line of the comparison table: one algorithm at one dataset size
struct ComparisonRow
{
    std::string algorithm;
    int n = 0; // dataset size
    int trials = 0; // how many searches were averaged
    double avgQueries = 0.0; // comparisons, or oracle queries for Grover
    double avgSortQueries = 0.0; // binary search only: comparisons spent sorting
    double successRate = 0.0; // fraction of searches that returned the target
    double avgTimeMicros = 0.0;
    double avgSuccessProb = 0.0; // Grover only: predicted chance of measuring the target
    bool hasSortQueries = false;
    bool isQuantum = false;
};

class ComparisonDriver
{
private:
    std::vector<std::unique_ptr<SearchAlgorithm>> algorithms;
    std::vector<ComparisonRow> rows;

    // T10: run one algorithm on every dataset given and average the results
    ComparisonRow runTrials(SearchAlgorithm& algo, const std::vector<std::vector<int>>& datasets,
                            const std::vector<int>& targets);
    // T10: find the row for one algorithm and size (nullptr if missing)
    const ComparisonRow* findRow(const std::string& algorithm, int n) const;

public:
    void addAlgorithm(std::unique_ptr<SearchAlgorithm> algo); // T10: driver takes ownership
    void addDefaultAlgorithms(unsigned int groverSeed); // T10: linear, binary, BFS, DFS, Grover

    void runOnDataset(const std::vector<int>& data, int target); // T9: one search each on given data
    void runAll(const std::vector<int>& sizes, int trials, unsigned int seed); // T10: random data per size

    void printTable() const; // T9/T10: all rows as a table
    void printSpeedupSummary() const; // T9/T10: linear vs Grover queries for each size

    const std::vector<ComparisonRow>& getRows() const {return rows;}
    void clearResults() {rows.clear();}
};
#endif
