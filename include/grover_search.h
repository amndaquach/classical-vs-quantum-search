// Grover's search, simulated on a classical computer with a vector of amplitudes
// Owner: Amanda
#ifndef GROVER_SEARCH_H
#define GROVER_SEARCH_H
#include <random>
#include <vector>
#include "search_algorithm.h"

class GroverSearch : public SearchAlgorithm
{
private:
    std::mt19937 rng; // used to simulate the final measurement
    int qubits; // qubits needed to label N items: ceil(log2 N)

    // T6: oracle, flips the sign of every amplitude whose item equals the target
    void applyOracle(std::vector<double>& amps, const std::vector<int>& data, int target) const;
    // T6: diffusion operator, reflects every amplitude about the mean amplitude
    void applyDiffusion(std::vector<double>& amps) const;

public:
    GroverSearch(); // random seed
    GroverSearch(unsigned int seed); // fixed seed, for repeatable tests

    // T6: run floor(pi/4 * sqrt(N)) Grover iterations, then measure once
    SearchResult search(const std::vector<int>& data, int target);

    int getQubits() const {return qubits;}
};
#endif
