# Floyd-Warshall

## Objective

Compute shortest-path distances between
all pairs of vertices in a directed graph.

## Dynamic Programming

$$
D_{ij}^{(k)}
=\min\left(
D_{ij}^{(k-1)},
D_{ik}^{(k-1)}+D_{kj}^{(k-1)}
\right)
$$

The intermediate-vertex loop must be
the outermost loop.

## Complexity

Time: O(V^3).

Space: O(V^2).

## Features

- Directed weighted graphs
- Unreachable-path representation
- Negative edges
- Negative-cycle detection
- Parallel-edge minimization

## Input

Vertex count and edge count, followed
by directed weighted edges.

Example:

    3 3
    0 1 4
    1 2 2
    0 2 9

Expected:

    0 4 6
    INF 0 2
    INF INF 0

## Run

    ./build/06-floyd-warshall

## Contribution Boundary

This is a newly prepared educational implementation.

It is not claimed to be an original 2025
assignment submission.
