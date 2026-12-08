// comparison driver: runs all search algorithms on the same data (T9, T10)
// Owner: Savannah and Amanda
#include "comparison_driver.h"
#include <iomanip>
#include <iostream>
#include "binary_search.h"
#include "breadth_first_search.h"
#include "data_generator.h"
#include "depth_first_search.h"
#include "grover_search.h"
#include "linear_search.h"
#include "timer.h"

// T10: the driver owns every algorithm added to it
void ComparisonDriver::addAlgorithm(std::unique_ptr<SearchAlgorithm> algo)
{
    algorithms.push_back(std::move(algo));
}

// T10: the five algorithms the project compares
void ComparisonDriver::addDefaultAlgorithms(unsigned int groverSeed)
{
    addAlgorithm(std::make_unique<LinearSearch>());
    addAlgorithm(std::make_unique<BinarySearch>());
    addAlgorithm(std::make_unique<BreadthFirstSearch>());
    addAlgorithm(std::make_unique<DepthFirstSearch>());
    addAlgorithm(std::make_unique<GroverSearch>(groverSeed));
}

// T10: run one algorithm on each dataset and average queries, time and success
ComparisonRow ComparisonDriver::runTrials(SearchAlgorithm& algo, const std::vector<std::vector<int>>& datasets,
                                          const std::vector<int>& targets)
{
    ComparisonRow row;
    row.algorithm = algo.getName();
    row.n = datasets.empty() ? 0 : datasets[0].size();
    row.trials = datasets.size();

    BinarySearch* binary = dynamic_cast<BinarySearch*>(&algo);
    row.hasSortQueries = (binary != nullptr);
    row.isQuantum = (dynamic_cast<GroverSearch*>(&algo) != nullptr);

    double totalQueries = 0.0;
    double totalSortQueries = 0.0;
    double totalTime = 0.0;
    double totalProb = 0.0;
    int successes = 0;

    for (std::size_t i = 0; i < datasets.size(); i++)
    {
        Timer timer; // every algorithm is timed the same way, from outside
        timer.start();
        SearchResult result = algo.search(datasets[i], targets[i]);
        timer.stop();

        totalQueries += result.queries;
        totalTime += timer.elapsedMicros();
        totalProb += result.successProb;
        if (result.success)
        {
            successes++;
        }
        if (binary != nullptr)
        {
            totalSortQueries += binary->getSortQueries();
        }
    }

    if (row.trials > 0)
    {
        row.avgQueries = totalQueries / row.trials;
        row.avgSortQueries = totalSortQueries / row.trials;
        row.avgTimeMicros = totalTime / row.trials;
        row.avgSuccessProb = totalProb / row.trials;
        row.successRate = static_cast<double>(successes) / row.trials;
    }
    return row;
}

// T9: one search per algorithm on the dataset the user generated
void ComparisonDriver::runOnDataset(const std::vector<int>& data, int target)
{
    std::vector<std::vector<int>> datasets = {data};
    std::vector<int> targets = {target};
    for (auto& algo : algorithms)
    {
        rows.push_back(runTrials(*algo, datasets, targets));
    }
}

// T10: for each size, make `trials` random datasets and run every algorithm on the same ones
void ComparisonDriver::runAll(const std::vector<int>& sizes, int trials, unsigned int seed)
{
    DataGenerator generator(seed);
    for (int n : sizes)
    {
        std::vector<std::vector<int>> datasets;
        std::vector<int> targets;
        for (int t = 0; t < trials; t++)
        {
            datasets.push_back(generator.generateUnsorted(n));
            targets.push_back(generator.pickTarget(datasets.back()));
        }
        for (auto& algo : algorithms)
        {
            rows.push_back(runTrials(*algo, datasets, targets));
        }
    }
}

// T9/T10: print every row, with a divider between dataset sizes
void ComparisonDriver::printTable() const
{
    std::ostream& out = std::cout;
    std::ios::fmtflags oldFlags = out.flags();
    std::streamsize oldPrecision = out.precision();

    out << std::left << std::setw(22) << "Algorithm"
        << std::right << std::setw(8) << "N"
        << std::setw(8) << "Trials"
        << std::setw(13) << "Avg queries"
        << std::setw(14) << "Sort queries"
        << std::setw(10) << "Success"
        << std::setw(11) << "Grover p"
        << std::setw(14) << "Avg time (us)" << std::endl;
    out << std::string(100, '-') << std::endl;

    out << std::fixed;
    int lastN = -1;
    for (const ComparisonRow& row : rows)
    {
        if (lastN != -1 && row.n != lastN)
        {
            out << std::string(100, '-') << std::endl;
        }
        lastN = row.n;

        out << std::left << std::setw(22) << row.algorithm
            << std::right << std::setw(8) << row.n
            << std::setw(8) << row.trials
            << std::setw(13) << std::setprecision(1) << row.avgQueries;

        if (row.hasSortQueries)
        {
            out << std::setw(14) << std::setprecision(1) << row.avgSortQueries;
        }
        else
        {
            out << std::setw(14) << "-";
        }

        out << std::setw(9) << std::setprecision(0) << row.successRate * 100.0 << "%";

        if (row.isQuantum)
        {
            out << std::setw(11) << std::setprecision(4) << row.avgSuccessProb;
        }
        else
        {
            out << std::setw(11) << "-";
        }

        out << std::setw(14) << std::setprecision(1) << row.avgTimeMicros << std::endl;
    }

    out.flags(oldFlags);
    out.precision(oldPrecision);
}

// T10: row lookup used by the speedup summary
const ComparisonRow* ComparisonDriver::findRow(const std::string& algorithm, int n) const
{
    for (const ComparisonRow& row : rows)
    {
        if (row.algorithm == algorithm && row.n == n)
        {
            return &row;
        }
    }
    return nullptr;
}

// T9/T10: how many times fewer queries Grover needed than linear search, per size
void ComparisonDriver::printSpeedupSummary() const
{
    std::ostream& out = std::cout;
    std::ios::fmtflags oldFlags = out.flags();
    std::streamsize oldPrecision = out.precision();

    out << "Query speedup (Linear Search / Grover's Search):" << std::endl;
    out << std::fixed << std::setprecision(1);

    int lastN = -1;
    for (const ComparisonRow& row : rows)
    {
        if (row.n == lastN)
        {
            continue;
        }
        lastN = row.n;

        const ComparisonRow* linear = findRow("Linear Search", row.n);
        const ComparisonRow* grover = findRow("Grover's Search", row.n);
        if (linear == nullptr || grover == nullptr)
        {
            continue;
        }

        out << "  N=" << std::setw(6) << row.n << ": " << std::setw(9) << linear->avgQueries
            << " vs " << std::setw(5) << grover->avgQueries << " queries";
        if (grover->avgQueries > 0.0)
        {
            out << " -> " << linear->avgQueries / grover->avgQueries << "x fewer";
        }
        else
        {
            out << " -> Grover needed no queries";
        }
        out << std::endl;
    }

    out.flags(oldFlags);
    out.precision(oldPrecision);
}
