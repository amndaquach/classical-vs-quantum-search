# Classical vs. Quantum Search

A C++ program that compares four classical search algorithms (linear, binary,
breadth-first and depth-first) with a simulation of **Grover's quantum search
algorithm** on unsorted lists of N integers.

Classical search on unsorted data needs about N/2 queries. Grover's algorithm
needs only about (π/4)·√N oracle queries. The program measures both, and shows
the gap growing with N (47× fewer queries at N = 4096).

EECE 2140 final project, by Savannah Tang and Amanda Quach.

---

## Contents

- [Requirements](#requirements)
- [Setting up the environment](#setting-up-the-environment)
- [Building and running](#building-and-running)
- [Using the program](#using-the-program)
- [Reproducing our results](#reproducing-our-results)
- [Project structure](#project-structure)
- [How the algorithms work](#how-the-algorithms-work)
- [Documentation](#documentation)

---

## Requirements

See [`requirements.txt`](requirements.txt). In short:

| Requirement | Version |
|---|---|
| C++ compiler | g++ 7 or newer (we used g++ 16.2.0), or clang++ 5 or newer |
| C++ standard | C++17 |
| Libraries | C++ standard library only, with no third-party packages |

There is nothing to install with `pip` or any other package manager. A C++17
compiler is all you need.

## Setting up the environment

Check whether a compiler is already installed:

```bash
g++ --version
```

If that prints a version of 7 or newer, skip to
[Building and running](#building-and-running). Otherwise, install one:

**Windows (what we used): MSYS2 / MinGW-w64**

1. Install MSYS2 from <https://www.msys2.org>.
2. Open the **MSYS2 UCRT64** terminal and run:
   ```bash
   pacman -S mingw-w64-ucrt-x86_64-gcc
   ```
3. Add `C:\msys64\ucrt64\bin` to your Windows `PATH`, then open a new terminal
   and check `g++ --version` again.

**macOS**

```bash
xcode-select --install
```

This installs `clang++`. On macOS the `g++` command runs clang, so the build
command below works as written.

**Linux (Debian / Ubuntu)**

```bash
sudo apt update
sudo apt install g++
```

## Building and running

Clone the repository and build from its top folder:

```bash
git clone https://github.com/amndaquach/classical-vs-quantum-search.git
cd classical-vs-quantum-search
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o search_app
```

The program should compile with **no warnings**.

Run it:

| Shell | Command |
|---|---|
| Git Bash, macOS, Linux | `./search_app` |
| Windows PowerShell | `.\search_app.exe` |
| Windows Command Prompt | `search_app.exe` |

## Using the program

The program shows a menu. Type a number and press Enter.

| Option | What it does | Needs a dataset? |
|---|---|---|
| 1 | Generate dataset: enter N to get a shuffled list of 1…N and a random target | |
| 2 | Linear search | yes |
| 3 | Binary search (sorts a copy first and reports the sorting cost) | yes |
| 4 | Breadth-first search | yes |
| 5 | Depth-first search | yes |
| 6 | Grover's search (quantum simulation) | yes |
| 7 | Run the classical search tests | no |
| 8 | Run the Grover tests | no |
| 9 | Performance report: all five algorithms on your dataset, with the theory | yes |
| 10 | Comparison table: averages over many datasets from N = 16 to 4096 | no |
| 0 | Exit | |

If you choose an option that needs a dataset before running option 1, the
program asks you to choose option 1 first. Invalid input (letters, negative
numbers, options outside 0–10) is rejected, and the program asks again.

### Example session

Generate 1000 items, then compare linear search with Grover's search (menus
removed for clarity; your target and index will differ, because the dataset is
random):

```text
> 1
Enter the size of the dataset(N): 1000
Data Generation Size: 1000
Target: 857

> 2
Algorithm: Linear Search
Target 857 found at index 331
Queries: 332

> 6
Algorithm: Grover's Search
Qubits: 10
Grover iterations: 24
Oracle queries: 24
Success probability: 0.9996
Measured index 331 (value 857)
Measurement found the target 857
Time: 342 microseconds

> 0
Exiting program.
```

Grover's search is probabilistic: occasionally a measurement misses the target.
The program says so, and you can run option 6 again.

## Reproducing our results

Options 7, 8 and 10 use **fixed random seeds**, so they give the same queries,
success rates and PASS/FAIL results on every machine. Only the times change,
because they depend on your computer.

After building, run the three options in one go:

```bash
printf '7\n8\n10\n0\n' | ./search_app
```

In Windows PowerShell or Command Prompt:

```powershell
cmd /c "(echo 7& echo 8& echo 10& echo 0) | .\search_app.exe"
```

(Avoid PowerShell's own pipe, `"7`n8`n10`n0" | .\search_app.exe`: Windows
PowerShell can add an invisible byte-order mark before the first line, so
option 7 is rejected as invalid input.)

Or start the program and choose 7, 8, 10 and then 0 yourself.

### Expected results

**Option 7: classical tests**

```text
Classical tests passed: 28 / 28
```

**Option 8: Grover tests**

```text
Grover tests passed: 24 / 24
```

These counts are for a fresh start. If you generate a dataset with option 1
first, the suites add checks on your dataset (32 / 32 and 25 / 25).

**Option 10: comparison table** (average queries; ten datasets per size, seed 42)

| N | Linear | Binary (search step) | BFS | DFS | Grover | Grover success probability |
|---:|---:|---:|---:|---:|---:|---:|
| 16 | 9.1 | 3.7 | 9.1 | 8.4 | 3.0 | 0.9613 |
| 64 | 30.0 | 5.2 | 30.0 | 29.3 | 6.0 | 0.9966 |
| 256 | 171.7 | 6.8 | 171.7 | 167.1 | 12.0 | 0.9999 |
| 1024 | 557.5 | 9.0 | 557.5 | 552.3 | 25.0 | 0.9995 |
| 4096 | 2365.6 | 10.7 | 2365.6 | 1980.3 | 50.0 | 0.9999 |

The table ends with the speedup of Grover's search over linear search:

```text
Query speedup (Linear Search / Grover's Search):
  N=    16:       9.1 vs   3.0 queries -> 3.0x fewer
  N=    64:      30.0 vs   6.0 queries -> 5.0x fewer
  N=   256:     171.7 vs  12.0 queries -> 14.3x fewer
  N=  1024:     557.5 vs  25.0 queries -> 22.3x fewer
  N=  4096:    2365.6 vs  50.0 queries -> 47.3x fewer
```

Option 10 takes well under a second. Options 3, 6 and 9 get slow for very
large N (above roughly 100,000), because the binary-search sort grows with N²
and the Grover simulation with N·√N.

## Project structure

```text
classical-vs-quantum-search/
├── README.md
├── requirements.txt
├── docs/                         reports (PDF) and the Excel project plan
├── include/                      headers, one per class
│   ├── search_result.h           SearchResult: what every search returns
│   ├── search_algorithm.h        SearchAlgorithm: abstract base class
│   ├── linear_search.h
│   ├── binary_search.h
│   ├── breadth_first_search.h
│   ├── depth_first_search.h
│   ├── grover_search.h
│   ├── data_generator.h          DataGenerator: random datasets and targets
│   ├── timer.h                   Timer: times each search
│   ├── comparison_driver.h       ComparisonDriver: runs every algorithm, builds tables
│   └── tasks.h                   menu functions and AppState
└── src/
    ├── main.cpp                  starts the menu
    ├── tasks.cpp                 menu, test suites (options 7–8), reports (options 9–10)
    └── one .cpp for each header above
```

## How the algorithms work

- **Linear search** checks items in order.
- **Binary search** sorts a copy (insertion sort), then halves the range each step.
- **BFS / DFS** treat the list as a binary tree in which node `i` has children
  `2i+1` and `2i+2`. BFS uses a queue and DFS uses a stack.
- **Grover's search** stores one amplitude per item, starting at 1/√N, then
  repeats ⌊(π/4)·√N⌋ times:
  - **oracle:** flip the sign of the target's amplitude;
  - **diffusion:** replace every amplitude `a` with `2·mean − a`.

  It then measures one index at random, with probability equal to its amplitude
  squared. The simulated success probabilities match the theoretical value
  sin²((2k+1)θ), where sin θ = 1/√N, to four decimal places.

## Documentation

The [`docs/`](docs/) folder contains:

- the iteration reports and the final report (PDF), including the system model,
  class design, test tables and results;
- `EECE2140_FinalProjectFramework.xlsx`, our project plan with the task table,
  timeline and contributions.
