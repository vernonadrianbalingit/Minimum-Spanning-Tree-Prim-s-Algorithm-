# Kingdom Expansion - Prim's Algorithm Implementation

This project implements Prim's algorithm to find the minimum spanning tree of a weighted graph. The problem is about connecting villages with roads at the minimum total cost.

## What it does

The program reads a graph from an input file and uses Prim's algorithm to find the minimum spanning tree. It outputs all the edges that should be built and the total cost.

I used a priority queue (min-heap) to make the algorithm efficient. The graph is stored as an adjacency matrix.

## Files

- `main.cpp` - Main program that loads the graph and runs Prim's algorithm
- `graph.h` / `graph.cpp` - Graph class with the MST implementation
- `input.txt` - Input file with graph data
- `makefile` - Build file
- `CMakeLists.txt` - CMake configuration

## How to build

You can build it with make:

```bash
make
```

This creates the executable `kingdom_expansion`.

Or use CMake:

```bash
mkdir build
cd build
cmake ..
make
```

To clean up:

```bash
make clean
```

## How to run

Just run the executable:

```bash
./kingdom_expansion
```

The program reads from `input.txt` in the current directory.

## Input format

The input file should have:
- First line: number of nodes (N) and number of edges (M)
- Next M lines: each line has two nodes and a weight (u v w)

Nodes are numbered starting from 1.

Example:

```
5 7
1 2 4
1 3 3
2 3 1
2 4 2
3 5 7
4 5 3
3 4 1
```

## Output

The program prints each edge in the MST and the total cost:

```
Minimum Spanning Tree:
Connecting village 1 to village 3
Connecting village 3 to village 2
Connecting village 3 to village 4
Connecting village 4 to village 5
Total Cost: 7
```

## Implementation notes

I implemented Prim's algorithm starting from node 0 (village 1). The algorithm uses a priority queue to always pick the minimum weight edge that connects a visited node to an unvisited one. I track visited nodes to avoid cycles and build the MST by keeping track of parent nodes.

The time complexity is O(E log V) and space complexity is O(V²) because of the adjacency matrix.

## Requirements

- C++17 compiler
- Make or CMake (depending on which build method you use)
