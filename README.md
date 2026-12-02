# Applied Algorithm Engineering

**Computational Methods for Control,
Scheduling & Network Optimization**

An engineering-oriented collection of C algorithms
exploring computational modeling, numerical
optimization, graph theory and system scheduling.

## Project Overview

This portfolio builds upon academic algorithm
development conducted during the second semester
of 2025.

The December 2026 portfolio edition reorganizes
the original engineering topics into standalone
programs with explicit input constraints,
technical documentation and automated tests.

The public implementations are revised educational
versions, not exact copies of the original submissions.

## Engineering Domains

| Module | Algorithm | Application |
|---|---|---|
| Deadlock Detection | DFS | Operating systems |
| PID Optimization | Grid search | Numerical feedback control |
| Process Scheduling | Stack | Process management |
| Event Scheduling | Min-Heap | Event-driven systems |
| Network Routing | Dijkstra | Network optimization |
| All-Pairs Shortest Path | Floyd-Warshall | Graph optimization |

## 01. Deadlock Detection

Detects directed cycles in a process
wait-for graph represented by an adjacency matrix.

Features:

- Recursive depth-first search
- Active recursion-path tracking
- Cycle reconstruction
- Circular vertex relabeling
- Input boundary validation

[Technical details](01-deadlock-detection/README.md)

## 02. PID Controller Optimization

Evaluates proportional, integral and derivative
gain combinations through numerical simulation.

Features:

- 1000 parameter combinations
- Two settling tolerance conditions
- First-order mathematical plant model
- Discrete numerical integration
- Integral accumulation limits
- Integral absolute error evaluation
- Overshoot measurement
- Score-based insertion sorting
- Top-ten parameter selection

The simulation does not connect to physical equipment.

[Technical details](02-pid-optimization/README.md)

## 03. Process Priority Scheduling

Explores priority-based processing using
two stack structures.

Features:

- Array-based stack representation
- Priority selection
- Stable handling of equal priorities
- Target-process execution-order calculation
- Capacity and input validation

[Technical details](03-process-scheduling/README.md)

## 04. Event Scheduling

Implements a minimum heap for logical
priority-based event processing.

Features:

- Upheap and downheap operations
- Minimum-priority extraction
- High and Low collision policies
- Duplicate event-name rejection
- Heap invariant verification

[Technical details](04-event-scheduler/README.md)

## 05. Network Routing

Computes shortest paths through a weighted graph.

Features:

- Adjacency-list representation
- Dijkstra shortest-path algorithm
- Edge relaxation
- Predecessor-based path reconstruction
- Unreachable-node handling
- Dynamic memory allocation and cleanup

The graph weights are hypothetical latency values,
not measurements from an actual computer network.

[Technical details](05-network-routing/README.md)

## 06. All-Pairs Shortest Path

Implements Floyd-Warshall as an additional
educational graph optimization example.

Features:

- Dynamic programming
- Directed weighted graphs
- All-pairs distance calculation
- Unreachable-path handling
- Negative-cycle detection

[Technical details](06-floyd-warshall/README.md)

## Algorithm Complexity

| Algorithm | Time complexity |
|---|---|
| Matrix-based DFS | O(V^2) |
| PID grid search and insertion sort | O(GT + G^2) |
| Two-stack scheduling | O(N^2) |
| Basic heap insertion and extraction | O(log N) |
| Heap collision adjustment | O(N) |
| Linear-selection Dijkstra | O(V^2 + E) |
| Floyd-Warshall | O(V^3) |

G denotes the number of gain combinations.
T denotes simulation steps per combination.

## Technical Documentation

- [Algorithm Analysis](docs/ALGORITHM_ANALYSIS.md)
- [Engineering Decisions](docs/ENGINEERING_DECISIONS.md)
- [Original Academic Work](docs/ORIGINAL_WORK.md)
- [Contributions](CONTRIBUTIONS.md)
- [Development History](CHANGELOG.md)

## Build

Requirements:

- C17-compatible compiler
- Make
- Python 3

From the repository root:

    make

Executables are generated in build/.

## Automated Tests

    make test

The suite checks selected normal, boundary,
and exceptional input conditions.

## Validation Evidence

- [Test Results](validation/TEST_RESULTS.txt)
- [SHA-256 Manifest](validation/SOURCE_MANIFEST.sha256)

Passing these tests establishes the behavior
of the tested software cases only.

## Publication Scope

Original course handouts, assignment templates,
personal identifiers and unreviewed academic
reports are excluded.

This repository contains revised educational
implementations and newly organized documentation.

## Related Engineering Portfolio

- [Accessible Dial](https://github.com/Dohyunee22/Accessible-Dial)
- [FPGA Digital Door Lock](https://github.com/Dohyunee22/FPGA-Digital-Door-Lock)
- [DDRoute Research Analysis](https://github.com/Dohyunee22/DDRoute-Research-Analysis)

---

Applied Algorithm Engineering / Portfolio Edition 2026
