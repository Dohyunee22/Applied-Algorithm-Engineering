# Engineering Decisions

## 1. Bounded Input Parsing

The original educational implementations
used direct formatted input.

The portfolio edition centralizes token
parsing and range checking.

This avoids reliance on personal student
identifiers and rejects invalid numerical input.

## 2. Explicit Graph State

Graph traversal state is stored together
with the graph instead of being managed
through unrelated global arrays.

DFS parent pointers are assigned only
when a new vertex is discovered.

## 3. Numerical Evaluation

The PID module preserves the original
parameter ranges and scoring weights.

The settling criterion is revised to
require a final uninterrupted in-band interval.

Results from different settling definitions
should not be compared as identical measurements.

## 4. Stable Priority Ordering

Process indices provide a deterministic
tie-breaking rule for equal priorities.

## 5. Heap Policy Separation

High and Low collision handling are
implemented as separate logical behaviors.

The heap property is checked after
insertion and extraction.

## 6. Dynamic Graph Storage

Dijkstra stores edges in linked adjacency lists.

Allocation failure is handled explicitly.
Allocated graph edges are released before exit.

## 7. Infinity Representation

Shortest-path calculations distinguish
unreachable distances from finite path costs.

Floyd-Warshall skips additions involving
the infinity sentinel.

## 8. Verification Boundaries

Automated tests cover selected software
behavior, not formal proof of correctness,
production deployment or hardware validation.
