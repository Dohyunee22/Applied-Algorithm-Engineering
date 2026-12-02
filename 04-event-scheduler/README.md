# Min-Heap Event Scheduler

## Objective

Manage logical events with an array-based
minimum heap and explicit priority policies.

## Heap Invariant

Every parent has an order value no greater
than either of its children.

The event with the smallest order is
stored at the root.

## Collision Policies

High policy:

The new event is inserted before the existing
event with the same order.

Existing order values at or above that
position are increased by one.

Low policy:

The existing event retains its relative
precedence, while the new event is inserted
immediately after it.

Higher order values are shifted accordingly.

## Complexity

- Standard heap insertion: O(log N)
- Standard extraction: O(log N)
- Collision search and adjustment: O(N)
- Additional invariant verification: O(N)

The checked public implementation therefore
has additional linear verification cost.

## Input

Policy (0 for Low, 1 for High),
event count, followed by event names and orders.

Example:

    0 3
    A 1
    B 1
    C 3

Expected:

    A 1
    B 2
    C 3

## Run

    ./build/04-event-scheduler

## Improvements

The original assignment implemented the Low
collision policy.

The revised version supports both policies,
validates event identifiers, checks integer
boundaries and handles an empty heap.
