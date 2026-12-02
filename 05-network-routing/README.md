# Network Routing with Dijkstra

## Objective

Determine a minimum-cost route through
a weighted undirected graph.

## Representation

An adjacency list stores outgoing edges.

Each undirected connection is represented
by two directed edge records.

## Relaxation

$$
d(v)\leftarrow\min(d(v),d(u)+w(u,v))
$$

The implementation selects the smallest
unvisited tentative distance by linear search.

## Complexity

Time: O(V^2 + E).

Space: O(V + E).

## Input

    vertices edges start target

Then provide one edge per line:

    source destination weight

All edge weights must be nonnegative.

## Run

    ./build/05-network-routing

## Original Assignment

The original network consisted of five
servers and three routers.

Its reported routes included total costs
of 16, 10 and 14 milliseconds.

These values refer to assigned graph weights,
not actual measured network latency.

## Improvements

The revised version accepts configurable graphs,
checks allocations and invalid weights,
reconstructs paths, and handles disconnected nodes.

The test suite includes the original
eight-node network topology.
