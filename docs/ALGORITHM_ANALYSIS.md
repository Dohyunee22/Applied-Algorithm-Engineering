# Algorithm Analysis

## Computational Models

The portfolio applies six computational
methods to distinct engineering problems.

## Graph Traversal

Depth-first search identifies cyclic dependencies.

The adjacency matrix implementation scans
all candidate neighbors for each vertex.

A simultaneous row and column permutation
changes labels without changing graph structure.

## Numerical Optimization

PID optimization evaluates a finite Cartesian
product of proportional, integral and derivative gains.

The objective combines tracking error,
overshoot and a finite-horizon settling metric.

The result is sensitive to:

- Model parameters
- Integration step size
- Search grid
- Simulation horizon
- Objective-function weights
- Settling-time definition

## Priority Scheduling

Two-stack scheduling selects a process using
priority followed by original index.

The implementation is deterministic but does
not provide constant-time priority extraction.

## Heap Scheduling

A minimum heap provides logarithmic
standard insertion and extraction.

The additional collision policy shifts
selected order values and therefore requires
linear work.

The public implementation additionally
checks the heap invariant.

## Single-source Shortest Paths

Dijkstra requires nonnegative edge weights.

The adjacency-list implementation uses
linear minimum-distance selection.

A binary heap could reduce selection costs
for suitable sparse graphs.

## All-pairs Shortest Paths

Floyd-Warshall progressively expands the
set of permitted intermediate vertices.

It supports negative edge weights but does
not provide finite shortest paths through
negative cycles.

The implementation reports negative cycles
rather than returning misleading distances.

## Complexity Summary

| Module | Time | Space |
|---|---|---|
| DFS | O(V^2) | O(V^2) |
| PID | O(GT + G^2) | O(G) |
| Stack scheduling | O(N^2) | O(N) |
| Checked heap operations | O(N) | O(N) |
| Dijkstra | O(V^2 + E) | O(V + E) |
| Floyd-Warshall | O(V^3) | O(V^2) |
