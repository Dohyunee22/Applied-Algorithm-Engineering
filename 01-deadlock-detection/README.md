# Deadlock Detection

## Objective

Detect a directed cycle in a process wait-for graph.

## Model

Vertices represent processes. A directed edge
represents a waiting dependency.

The graph is stored in a binary adjacency matrix.

For the simplified wait-for graph model used
here, a cycle is treated as a deadlock indication.

## Algorithm

DFS uses three vertex states:

- 0: Unvisited
- 1: Active recursion path
- 2: Completed

An edge to an active ancestor indicates a cycle.
Parent pointers reconstruct the cycle.

## Vertex Relabeling

Both matrix dimensions are shifted by the
same cyclic permutation.

This changes vertex labels but preserves
the existence of cycles.

## Complexity

Time: O(V^2), because an adjacency matrix is scanned.

Space: O(V^2) for graph storage and O(V)
for traversal state and recursion.

## Input

Number of vertices, followed by the square
binary adjacency matrix and a nonnegative shift.

Example:

    3
    0 1 0
    0 0 1
    1 0 0
    0

Run:

    ./build/01-deadlock-detection

Expected cycle:

    0 -> 1 -> 2 -> 0

## Improvements

The portfolio edition replaces student-ID-based
input with an explicit shift parameter.

It also adds bounded input parsing, correct
DFS parent management and closed-cycle output.
