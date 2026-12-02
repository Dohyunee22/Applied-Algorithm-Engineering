# Process Priority Scheduling

## Objective

Determine the execution order of logical processes
using two array-based stacks.

## Scheduling Rule

Smaller numerical priority values are executed first.

Equal priorities are resolved using the original
process index.

## Algorithm

1. Find the best process in the main stack.
2. Move elements above it into a temporary stack.
3. Remove and record the selected process.
4. Restore the temporary elements.
5. Repeat until all processes are processed.

## Complexity

Time: O(N^2).

Space: O(N).

## Input

Process count, priorities, and zero-based target index.

Example:

    4
    3 1 1 2
    2

Expected:

    ORDER: 1 2 3 0
    TARGET_ORDER: 2

## Run

    ./build/03-process-scheduling

## Scope

This is an educational priority-scheduling model.

It does not simulate preemption, concurrent arrivals,
process execution durations or operating-system kernels.
