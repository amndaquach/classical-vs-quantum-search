#include "tasks.h"
#include <iostream>
#include <limits>
#include "data_generator.h"
#include "linear_search.h"
#include "binary_search.h"
#include "breadth_first_search.h"
#include "depth_first_search.h"
#include "grover_search.h"
#include <iomanip>
using namespace std;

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

void runMenu() {
    AppState state;
    int option = -1;

    do {
        printMenu();
        if (!(cin >> option)) {
            cin.clear();
            cout << "Invalid input. Please enter an option between 0 and 10." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            option = -1;
            continue;
        }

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

    cout << "Aglorithm: " << binary.getName() << endl;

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

void classicalSearchTests(AppState& state) {
    (void)state;
    cout << "Classical search tests not yet implemented." << endl;
}

void groversSearchTests(AppState& state) {
    (void)state;
    cout << "Grover's search tests not yet implemented." << endl;
}

void performanceReport(AppState& state) {
    (void)state;
    cout << "Performance report not yet implemented." << endl;
}

void comparisonTable(AppState& state) {
    (void)state;
    cout << "Comparison table not yet implemented." << endl;
}

