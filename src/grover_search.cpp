// Grover's search simulation (T6)
// Owner: Amanda and Savannah
#include "grover_search.h"
#include <chrono>
#include <cmath>

GroverSearch::GroverSearch() : SearchAlgorithm("Grover's Search")
{
    std::random_device rnd;
    rng.seed(rnd());
    qubits = 0;
}

GroverSearch::GroverSearch(unsigned int seed) : SearchAlgorithm("Grover's Search")
{
    rng.seed(seed);
    qubits = 0;
}

// T6: oracle, one call counts as one query
void GroverSearch::applyOracle(std::vector<double>& amps, const std::vector<int>& data, int target) const
{
    int n = amps.size();
    for (int i = 0; i < n; i++)
    {
        if (data[i] == target)
        {
            amps[i] = -amps[i];
        }
    }
}

// T6: diffusion, each amplitude a becomes 2 * mean - a
void GroverSearch::applyDiffusion(std::vector<double>& amps) const
{
    double sum = 0.0;
    for (double a : amps)
    {
        sum += a;
    }
    double mean = sum / amps.size();

    for (double& a : amps)
    {
        a = 2.0 * mean - a;
    }
}

// T6: full Grover run on the dataset
SearchResult GroverSearch::search(const std::vector<int>& data, int target)
{
    SearchResult result; // starts with foundIndex = -1, queries = 0
    qubits = 0;

    int n = data.size();
    if (n == 0)
    {
        return result;
    }

    auto start = std::chrono::steady_clock::now();

    while ((1LL << qubits) < n)
    {
        qubits++;
    }

    // start in an equal superposition: every item has amplitude 1/sqrt(N)
    std::vector<double> amps(n, 1.0 / std::sqrt(static_cast<double>(n)));

    // optimal number of iterations for one marked item
    const double pi = std::acos(-1.0);
    int iterations = static_cast<int>(std::floor(pi / 4.0 * std::sqrt(static_cast<double>(n))));

    for (int k = 0; k < iterations; k++)
    {
        applyOracle(amps, data, target);
        applyDiffusion(amps);
    }
    result.iterations = iterations;
    result.queries = iterations; // one oracle call per iteration

    // probability of measuring each item is its amplitude squared
    std::vector<double> probs(n);
    for (int i = 0; i < n; i++)
    {
        probs[i] = amps[i] * amps[i];
        if (data[i] == target)
        {
            result.successProb += probs[i];
        }
    }

    // simulate one measurement
    std::discrete_distribution<int> measure(probs.begin(), probs.end());
    int measured = measure(rng);
    result.foundIndex = measured;
    result.success = (data[measured] == target);

    auto end = std::chrono::steady_clock::now();
    result.timeMicros = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
    return result;
}
