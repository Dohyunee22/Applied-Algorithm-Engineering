# PID Controller Optimization

## Objective

Evaluate discrete PID gain combinations
against a first-order mathematical system.

This module is a software simulation only.

## Mathematical Model

$$
\dot y=-y+u
$$

$$
e_k=1-y_k
$$

$$
I_k=\operatorname{clip}(I_{k-1}+e_k\Delta t,-5,5)
$$

$$
u_k=K_pe_k+K_iI_k+K_d
\frac{e_k-e_{k-1}}{\Delta t}
$$

The plant state is updated using explicit Euler
integration.

$$
y_{k+1}=y_k+\Delta t(-y_k+u_k)
$$

## Parameter Grid

| Parameter | Range | Values |
|---|---|---:|
| Kp | 0.2 to 2.0 | 10 |
| Ki | 0.05 to 0.5 | 10 |
| Kd | 0.05 to 0.5 | 10 |

Total combinations: 1000.

## Simulation Configuration

- Time step: 0.01
- Steps per combination: 1000
- Reference value: 1.0
- Tolerances: 0.05 and 0.02
- Integral limit: -5 to +5

## Evaluation

$$
J=\mathrm{IAE}+0.2M_p+0.5T_s
$$

IAE is approximated by a discrete sum.
Overshoot is expressed as a percentage.

The revised settling metric uses the final
uninterrupted in-band interval, requiring at
least 50 consecutive samples before the
simulation horizon ends.

Unsettled cases receive the 10-second horizon
as their settling penalty and are explicitly
identified in the output.

## Complexity

For G gain combinations and T simulation steps:

- Simulation: O(GT)
- Insertion sort: O(G^2) worst case
- Results storage: O(G)

## Run

    ./build/02-pid-optimization

## Limitations

The best result is the lowest-scoring combination
within the selected parameter grid and model.

It is not a proof of globally optimal PID gains,
closed-loop stability or physical-system performance.

The revised settling definition can produce
results different from the original assignment.
