SPPU DAA Lab Practicals (LP1)

This repository contains the C++ and Java implementations for the Design and Analysis of Algorithms (DAA) lab practicals for Savitribai Phule Pune University (SPPU).

The goal of this collection is to demonstrate the application of various algorithmic paradigms to solve classic computer science problems.

Implemented Algorithms

This repository covers the following practicals, each implemented in C++ and Java:

#

Problem

Algorithmic Paradigm

1.

Knapsack Problem

Greedy (Fractional) & Dynamic Programming (0/1) 
 Demonstrates why the greedy approach fails for the 0/1 problem.

2.

Bellman-Ford Algorithm

Dynamic Programming 
 Finds shortest paths in a graph with negative weight edges and detects negative cycles.

3.

N-Queens Problem

Backtracking 
 Finds all possible configurations to place N queens on an NxN chessboard safely.

4.

Travelling Salesman Problem (TSP)

Least Cost (LC) Branch and Bound 
 Finds the shortest possible route that visits each city exactly once and returns to the origin.

Repository Structure

.
├── .gitignore        # Tells Git which files to ignore
├── README.md         # This file
├── cpp/              # C++ implementations
│   ├── knapsack_comparison.cpp
│   ├── bellman_ford.cpp
│   ├── n_queens.cpp
│   └── tsp_branch_and_bound.cpp
└── java/             # Java implementations
    ├── KnapsackComparison.java
    ├── BellmanFord.java
    ├── NQueens.java
    └── TSPBranchAndBound.java


How to Compile and Run (Example)

Instructions will vary slightly by operating system.

C++

# Example for N-Queens
g++ -o n_queens cpp/n_queens.cpp -std=c++17
./n_queens


Java

# Example for N-Queens
javac java/NQueens.java
java -cp java NQueens
