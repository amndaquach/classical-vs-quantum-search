// Menu, tests, and reports
#include "tasks.h"
#include <iostream>
#include <limits>
#include "data_generator.h"
#include "linear_search.h"
#include "binary_search.h"
#include "breadth_first_search.h"
#include "depth_first_search.h"
#include "grover_search.h"
#include "comparison_driver.h"
#include <random>
#include <iomanip>
#include <algorithm>
#include <cmath>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

// prints the menu options 
void printMenu() {
    cout << "===== Classical vs. Quantum Search =====\nEnter the number of the menu option: " << endl;
    cout << "1. Generate dataset\n"
        << "2. Linear Search\n"
        << "3. Binary Search\n"
        << "4. Breadth-First Search\n"
        << "5. Depth-First Search\n"
        << "6. Grover's Search (quantum simulation)\n"
        << "7. Run classical search tests\n"
        << "8. Run Grover tests\n"
        << "9. Performance Report\n"
        << "10. Comparison Table\n"
        << "0. Exit" << endl;
}

// reads choices until exit
void runMenu() {
    AppState state;
    int option = -1;

    do {
        printMenu();
        if (!(cin >> option)) {
            // B4: input has ended (end of file), so there is nothing more to read
            if (cin.eof())
            {
                cout << "\nNo more input. Exiting program." << endl;
                break;
            }
            cin.clear();
            cout << "Invalid input. Please enter an option between 0 and 10." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            option = -1;
            continue;
        }

        // run action based on chosen number
        switch (option) {
            case 1: generateDataset(state); break;
            case 2: linearSearch(state); break; 
            case 3: binarySearch(state); break;
            case 4: breadthFirstSearch(state); break;
            case 5: depthFirstSearch(state); break;
            case 6: groversSearch(state); break;
            case 7: classicalSearchTests(state); break;
            case 8: groversSearchTests(state); break;
            case 9: performanceReport(state); break;
            case 10: comparisonTable(state); break;
            case 0: cout << "Exiting program." << endl; break;
            default: cout << "Invalid option. Please enter a number between 0 and 10." << endl;
        }
    } while (option !=0);
}

void generateDataset(AppState& state) {
    int N;

    cout << "Enter the size of the dataset(N): ";

    // number has to be positive and a whole number
    while (!(cin >> N) || N <= 0)
    {
        // B4: input has ended (end of file), so stop asking and keep the old dataset
        if (cin.eof())
        {
            cout << "\nNo more input. Dataset not changed." << endl;
            return;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter the size of the dataset(N): ";
    }

    DataGenerator generator;
    state.data = generator.generateUnsorted(N);
    state.target = generator.pickTarget(state.data);

    cout << "Data Generation Size: " << N << endl;
    cout << "Target: " << state.target << endl;
}

void linearSearch(AppState& state) {
    // make sure there is a dataset first
    if (state.data.empty())
    {
        cout << "Choose option 1 first. No dataset currently." << endl;
        return;
    }

    LinearSearch linear;
    SearchResult result = linear.search(state.data, state.target);

    cout << "Algorithm: " << linear.getName() << endl;
    if (result.success)
    {
        cout << "Target " << state.target << " found at index " << result.foundIndex << endl;
    }
    else
    {
        cout << "Target " << state.target << " not found" << endl;
    }
    cout << "Queries: " << result.queries << endl;
}

void binarySearch(AppState& state) {
    // make sure there is a dataset first
    if (state.data.empty())
    {
        cout << "Choose option 1 first. No dataset currently." << endl;
        return;
    }

    BinarySearch binary;
    SearchResult result = binary.search(state.data, state.target);

    cout << "Algorithm: " << binary.getName() << endl;

    if (result.success)
    {
        cout << "Target " << state.target << " found at sorted index " << result.foundIndex << endl;
    }
    else
    {
        cout << "Target " << state.target << " not found" << endl;
    }
    cout << "Search Queries: " << result.queries << endl;
    cout << "Sort Queries: " << binary.getSortQueries() << endl;
}

// T4: menu option 4, runs BFS on the current dataset
void breadthFirstSearch(AppState& state) {
    // make sure there is a dataset first
    if (state.data.empty())
    {
        cout << "Choose option 1 first. No dataset currently." << endl;
        return;
    }

    BreadthFirstSearch bfs;
    SearchResult result = bfs.search(state.data, state.target);

    cout << "Algorithm: " << bfs.getName() << endl;
    if (result.success)
    {
        cout << "Target " << state.target << " found at index " << result.foundIndex << endl;
    }
    else
    {
        cout << "Target " << state.target << " not found" << endl;
    }
    cout << "Queries: " << result.queries << endl;
    cout << "Nodes visited: " << bfs.getNodesVisited() << endl;
    cout << "Time: " << result.timeMicros << " microseconds" << endl;
}

// T5: menu option 5, runs DFS on the current dataset
void depthFirstSearch(AppState& state) {
    // make sure there is a dataset first
    if (state.data.empty())
    {
        cout << "Choose option 1 first. No dataset currently." << endl;
        return;
    }

    DepthFirstSearch dfs;
    SearchResult result = dfs.search(state.data, state.target);

    cout << "Algorithm: " << dfs.getName() << endl;
    if (result.success)
    {
        cout << "Target " << state.target << " found at index " << result.foundIndex << endl;
    }
    else
    {
        cout << "Target " << state.target << " not found" << endl;
    }
    cout << "Queries: " << result.queries << endl;
    cout << "Nodes visited: " << dfs.getNodesVisited() << endl;
    cout << "Max depth reached: " << dfs.getMaxDepth() << endl;
    cout << "Time: " << result.timeMicros << " microseconds" << endl;
}

// T6: menu option 6, runs the Grover simulation on the current dataset
void groversSearch(AppState& state) {
    // make sure there is a dataset first
    if (state.data.empty())
    {
        cout << "Choose option 1 first. No dataset currently." << endl;
        return;
    }

    GroverSearch grover;
    SearchResult result = grover.search(state.data, state.target);

    cout << "Algorithm: " << grover.getName() << endl;
    cout << "Qubits: " << grover.getQubits() << endl;
    cout << "Grover iterations: " << result.iterations << endl;
    cout << "Oracle queries: " << result.queries << endl;
    cout << fixed << setprecision(4)
         << "Success probability: " << result.successProb << endl;
    cout.unsetf(ios::fixed);
    cout << setprecision(6);
    cout << "Measured index " << result.foundIndex
         << " (value " << state.data[result.foundIndex] << ")" << endl;
    if (result.success)
    {
        cout << "Measurement found the target " << state.target << endl;
    }
    else
    {
        cout << "Measurement missed the target " << state.target << " (run again to retry)" << endl;
    }
    cout << "Time: " << result.timeMicros << " microseconds" << endl;
}

// T7/T8: prints one PASS/FAIL line and updates the counters
static void reportCheck(const string& label, bool ok, const string& detail, int& passed, int& total)
{
    total++;
    if (ok)
    {
        passed++;
    }
    cout << (ok ? "[PASS] " : "[FAIL] ") << label;
    if (!detail.empty())
    {
        cout << "  (" << detail << ")";
    }
    cout << endl;
}

// T7: largest number of halving steps binary search can take on N items
static int binarySearchMaxQueries(int n)
{
    int steps = 0;
    while (n > 0)
    {
        steps++;
        n /= 2;
    }
    return steps;
}

// T7: menu option 7, checks every classical search on fixed datasets
void classicalSearchTests(AppState& state) {
    LinearSearch linear;
    BinarySearch binary;
    BreadthFirstSearch bfs;
    DepthFirstSearch dfs;

    // every algorithm is run through the SearchAlgorithm base class
    vector<SearchAlgorithm*> algorithms = {&linear, &binary, &bfs, &dfs};
    const vector<int> sizes = {1, 10, 1000};

    int passed = 0;
    int total = 0;
    cout << "===== Classical search tests =====" << endl;

    for (int n : sizes)
    {
        DataGenerator generator(42); // fixed seed so the tests repeat exactly
        vector<int> data = generator.generateUnsorted(n);
        int target = generator.pickTarget(data);
        int missing = n + 1; // data holds 1..N, so N+1 is never present

        vector<int> sorted = data;
        sort(sorted.begin(), sorted.end());

        for (SearchAlgorithm* algo : algorithms)
        {
            bool isBinary = (algo == &binary);
            int maxQueries = isBinary ? binarySearchMaxQueries(n) : n;
            string prefix = algo->getName() + ", N=" + to_string(n);

            // normal case: target is in the data
            SearchResult found = algo->search(data, target);
            const vector<int>& searched = isBinary ? sorted : data; // binary reports a sorted index
            bool rightItem = found.success && found.foundIndex >= 0 && found.foundIndex < n
                             && searched[found.foundIndex] == target;
            bool queriesOk = found.queries >= 1 && found.queries <= maxQueries;
            reportCheck(prefix + ", target present", rightItem && queriesOk,
                        "index " + to_string(found.foundIndex) + ", queries " + to_string(found.queries)
                        + " / max " + to_string(maxQueries), passed, total);

            // invalid case: target is not in the data
            SearchResult absent = algo->search(data, missing);
            bool notFound = !absent.success && absent.foundIndex == -1;
            bool checkedAll = isBinary ? absent.queries <= maxQueries : absent.queries == n;
            reportCheck(prefix + ", target absent", notFound && checkedAll,
                        "queries " + to_string(absent.queries), passed, total);
        }
    }

    // edge case: empty dataset must not crash
    vector<int> empty;
    for (SearchAlgorithm* algo : algorithms)
    {
        SearchResult result = algo->search(empty, 1);
        reportCheck(algo->getName() + ", empty dataset",
                    !result.success && result.foundIndex == -1 && result.queries == 0,
                    "", passed, total);
    }

    // integration: all four searches on the dataset from option 1, if there is one
    if (!state.data.empty())
    {
        vector<int> sorted = state.data;
        sort(sorted.begin(), sorted.end());
        for (SearchAlgorithm* algo : algorithms)
        {
            SearchResult result = algo->search(state.data, state.target);
            const vector<int>& searched = (algo == &binary) ? sorted : state.data;
            bool ok = result.success && searched[result.foundIndex] == state.target;
            reportCheck(algo->getName() + ", current dataset (N=" + to_string(state.data.size()) + ")",
                        ok, "queries " + to_string(result.queries), passed, total);
        }
    }
    else
    {
        cout << "(No dataset from option 1, skipping current-dataset checks)" << endl;
    }

    cout << "Classical tests passed: " << passed << " / " << total << endl;
}

// T8: menu option 8, checks the Grover simulation against the theory
void groversSearchTests(AppState& state) {
    const double pi = acos(-1.0);
    const vector<int> sizes = {1, 4, 16, 64, 1024};

    int passed = 0;
    int total = 0;
    cout << "===== Grover's search tests =====" << endl;
    cout << fixed << setprecision(4);

    for (int n : sizes)
    {
        DataGenerator generator(42);
        vector<int> data = generator.generateUnsorted(n);
        int target = generator.pickTarget(data);

        GroverSearch grover(2140); // fixed seed so the measurement repeats
        SearchResult result = grover.search(data, target);

        int expectedIterations = static_cast<int>(floor(pi / 4.0 * sqrt(static_cast<double>(n))));
        int expectedQubits = 0;
        while ((1 << expectedQubits) < n)
        {
            expectedQubits++;
        }
        string prefix = "Grover, N=" + to_string(n);

        reportCheck(prefix + ", iterations = floor(pi/4 * sqrt(N))",
                    result.iterations == expectedIterations && result.queries == expectedIterations,
                    to_string(result.iterations) + " iterations, " + to_string(result.queries) + " oracle queries",
                    passed, total);
        reportCheck(prefix + ", qubits = ceil(log2 N)", grover.getQubits() == expectedQubits,
                    to_string(grover.getQubits()) + " qubits", passed, total);

        ostringstream prob;
        prob << fixed << setprecision(4) << result.successProb;
        reportCheck(prefix + ", success probability >= 0.9", result.successProb >= 0.9,
                    "p = " + prob.str(), passed, total);

        // measured index must point to a real item
        bool validIndex = result.foundIndex >= 0 && result.foundIndex < n;
        bool consistent = validIndex && (result.success == (data[result.foundIndex] == target));
        reportCheck(prefix + ", measurement is a valid index", consistent,
                    "measured index " + to_string(result.foundIndex), passed, total);
    }

    // invalid case: target is not in the data, so nothing can be amplified
    {
        DataGenerator generator(42);
        vector<int> data = generator.generateUnsorted(64);
        GroverSearch grover(2140);
        SearchResult result = grover.search(data, 65);
        reportCheck("Grover, N=64, target absent", !result.success && result.successProb < 1e-9,
                    "", passed, total);
    }

    // edge case: empty dataset must not crash
    {
        GroverSearch grover(2140);
        vector<int> empty;
        SearchResult result = grover.search(empty, 1);
        reportCheck("Grover, empty dataset",
                    !result.success && result.foundIndex == -1 && result.queries == 0, "", passed, total);
    }

    // same seed, same data -> same measurement
    {
        DataGenerator generator(42);
        vector<int> data = generator.generateUnsorted(64);
        int target = generator.pickTarget(data);
        GroverSearch first(7);
        GroverSearch second(7);
        int a = first.search(data, target).foundIndex;
        int b = second.search(data, target).foundIndex;
        reportCheck("Grover, fixed seed gives repeatable result", a == b, "", passed, total);
    }

    // run many times: measured success rate should match the predicted probability
    {
        const int trials = 500;
        DataGenerator generator(42);
        vector<int> data = generator.generateUnsorted(64);
        int target = generator.pickTarget(data);
        GroverSearch grover(2140);

        int hits = 0;
        double predicted = 0.0;
        for (int t = 0; t < trials; t++)
        {
            SearchResult result = grover.search(data, target);
            predicted = result.successProb;
            if (result.success)
            {
                hits++;
            }
        }
        double rate = static_cast<double>(hits) / trials;
        ostringstream detail;
        detail << fixed << setprecision(4) << "measured " << rate << ", predicted " << predicted;
        reportCheck("Grover, N=64, success rate over 500 runs", fabs(rate - predicted) <= 0.05,
                    detail.str(), passed, total);
    }

    // integration: Grover on the dataset from option 1, if there is one
    if (!state.data.empty())
    {
        GroverSearch grover(2140);
        SearchResult result = grover.search(state.data, state.target);
        int n = state.data.size();
        int expectedIterations = static_cast<int>(floor(pi / 4.0 * sqrt(static_cast<double>(n))));
        ostringstream detail;
        detail << fixed << setprecision(4) << result.iterations << " iterations, p = " << result.successProb;
        reportCheck("Grover, current dataset (N=" + to_string(n) + ")",
                    result.iterations == expectedIterations, detail.str(), passed, total);
    }
    else
    {
        cout << "(No dataset from option 1, skipping current-dataset check)" << endl;
    }

    cout.unsetf(ios::fixed);
    cout << setprecision(6);
    cout << "Grover tests passed: " << passed << " / " << total << endl;
}

// T9: menu option 9, runs every algorithm once on the current dataset and compares with theory
void performanceReport(AppState& state) {
    // make sure there is a dataset first
    if (state.data.empty())
    {
        cout << "Choose option 1 first. No dataset currently." << endl;
        return;
    }

    int n = state.data.size();
    cout << "===== Performance report (N=" << n << ", target " << state.target << ") =====" << endl;

    ComparisonDriver driver;
    driver.addDefaultAlgorithms(random_device{}());
    driver.runOnDataset(state.data, state.target);
    driver.printTable();

    // what the theory says to expect for this N
    const double pi = acos(-1.0);
    int groverIterations = static_cast<int>(floor(pi / 4.0 * sqrt(static_cast<double>(n))));
    int binarySteps = static_cast<int>(floor(log2(static_cast<double>(n)))) + 1;

    cout << fixed << setprecision(1);
    cout << endl << "Expected queries (theory) for N=" << n << ":" << endl;
    cout << "  Linear / BFS / DFS : about N/2 = " << n / 2.0 << " on average, N = " << n << " worst case" << endl;
    cout << "  Binary search      : at most floor(log2 N)+1 = " << binarySteps
         << ", plus about N^2/4 = " << n * static_cast<double>(n) / 4.0 << " to sort first" << endl;
    cout << "  Grover's search    : floor(pi/4 * sqrt(N)) = " << groverIterations << " oracle queries" << endl;
    cout.unsetf(ios::fixed);
    cout << setprecision(6) << endl;

    driver.printSpeedupSummary();
    cout << "(One run per algorithm, so the numbers change with every dataset. Use option 10 for averages.)" << endl;
}

// T10: menu option 10, averages every algorithm over random datasets of growing size
void comparisonTable(AppState& state) {
    (void)state; // option 10 makes its own datasets so the table is the same every run

    const vector<int> sizes = {16, 64, 256, 1024, 4096};
    const int trials = 10;
    const unsigned int seed = 42; // fixed seeds so every run prints the same table

    cout << "===== Comparison table (" << trials << " random datasets per size, seed " << seed << ") =====" << endl;
    cout << "Running..." << endl;

    ComparisonDriver driver;
    driver.addDefaultAlgorithms(2140);
    driver.runAll(sizes, trials, seed);
    driver.printTable();
    cout << endl;
    driver.printSpeedupSummary();
    cout << "Classical searches grow with N, binary with log N (plus sorting), Grover with sqrt N." << endl;
}

