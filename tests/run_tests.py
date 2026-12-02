from pathlib import Path
import subprocess
import math
import random

root = Path(__file__).resolve().parents[1]
checks = 0

def run(module, data="", code=0):
    result = subprocess.run(
        [str(root / "build" / module)],
        input=data,
        capture_output=True,
        text=True,
        timeout=10
    )

    assert result.returncode == code, (
        module,
        result.returncode,
        result.stderr,
        result.stdout
    )

    return result.stdout.strip()

def check(label, condition):
    global checks
    assert condition, label
    checks += 1
    print("PASS:", label)

# ------------------------------------------------------------
# DEADLOCK
# ------------------------------------------------------------

module = "01-deadlock-detection"

check(
    "DFS directed cycle",
    run(module, "3 0 1 0 0 0 1 1 0 0 0")
    == "DEADLOCK\nCYCLE: 0 -> 1 -> 2 -> 0"
)

check(
    "DFS acyclic graph",
    run(module, "3 0 1 0 0 0 1 0 0 0 0")
    == "NO DEADLOCK"
)

check(
    "DFS self loop",
    run(module, "1 1 0")
    == "DEADLOCK\nCYCLE: 0 -> 0"
)

check(
    "DFS relabeling preserves cycle",
    run(module, "3 0 1 0 0 0 1 1 0 0 2")
    == "DEADLOCK\nCYCLE: 0 -> 1 -> 2 -> 0"
)

run(module, "21", code=1)
check("DFS invalid dimension rejected", True)

run(module, "1 2 0", code=1)
check("DFS invalid matrix value rejected", True)

# ------------------------------------------------------------
# PID
# ------------------------------------------------------------

module = "02-pid-optimization"

output = run(module)
groups = output.split("eps=")[1:]

check("PID two tolerance groups", len(groups) == 2)

def evaluate_reference(kp, ki, kd, eps):
    y = integral = previous = iae = peak = 0.0
    streak = 0

    for _ in range(1000):
        e = 1.0 - y

        integral = max(
            -5.0,
            min(5.0, integral + 0.01 * e)
        )

        u = (
            kp * e +
            ki * integral +
            kd * (e - previous) / 0.01
        )

        previous = e

        y += 0.01 * (u - y)

        err = abs(1.0 - y)

        iae += 0.01 * err
        peak = max(peak, y)

        streak = streak + 1 if err < eps else 0

    overshoot = 100 * max(0.0, peak - 1.0)

    settled = streak >= 50

    ts = (
        (1001 - streak) * 0.01
        if settled
        else 10.0
    )

    return iae + 0.2 * overshoot + 0.5 * ts

for group, eps in zip(groups, [0.05, 0.02]):
    lines = group.splitlines()

    check(
        f"PID grid size {eps}",
        lines[0] == f"{eps:.2f} combinations=1000"
    )

    rows = [
        list(map(float, line.split()))
        for line in lines[2:]
    ]

    check(f"PID top ten {eps}", len(rows) == 10)

    scores = []

    for rank, row in enumerate(rows, 1):
        actual_rank, kp, ki, kd, iae, os, ts, score, settled = row

        assert actual_rank == rank

        assert all(math.isfinite(x) for x in row)

        assert 0.2 <= kp <= 2.0
        assert 0.05 <= ki <= 0.5
        assert 0.05 <= kd <= 0.5

        assert iae >= 0 and os >= 0
        assert 0 <= ts <= 10
        assert settled in (0, 1)

        assert abs(
            score - (iae + 0.2 * os + 0.5 * ts)
        ) < 1e-7

        scores.append(score)

    check(
        f"PID score consistency {eps}",
        scores == sorted(scores)
    )

    reference_scores = sorted(
        evaluate_reference(
            0.2 * p,
            0.05 * i,
            0.05 * d,
            eps
        )
        for p in range(1, 11)
        for i in range(1, 11)
        for d in range(1, 11)
    )

    check(
        f"PID reference top-ten scores {eps}",
        all(
            abs(a - b) < 1e-7
            for a, b in zip(
                scores, reference_scores[:10]
            )
        )
    )

# ------------------------------------------------------------
# PROCESS SCHEDULING
# ------------------------------------------------------------

module = "03-process-scheduling"

check(
    "Stack priority and stable tie",
    run(module, "4 3 1 1 2 2")
    == "ORDER: 1 2 3 0\nTARGET_ORDER: 2"
)

check(
    "Stack single process",
    run(module, "1 5 0")
    == "ORDER: 0\nTARGET_ORDER: 1"
)

run(module, "3 1 2 3 3", code=1)
check("Stack invalid target rejected", True)

rng = random.Random(2026)

for _ in range(100):
    n = rng.randint(1, 20)
    priorities = [rng.randint(1, 9) for _ in range(n)]
    target = rng.randrange(n)

    expected = sorted(
        range(n),
        key=lambda i: (priorities[i], i)
    )

    data = " ".join(map(
        str, [n, *priorities, target]
    ))

    output = run(module, data)

    expected_output = (
        "ORDER: " +
        " ".join(map(str, expected)) +
        "\nTARGET_ORDER: " +
        str(expected.index(target) + 1)
    )

    assert output == expected_output

check("Stack 100 seeded reference cases", True)

# ------------------------------------------------------------
# MIN HEAP
# ------------------------------------------------------------

module = "04-event-scheduler"

check(
    "Heap Low collision policy",
    run(module, "0 3 A 1 B 1 C 3")
    == "A 1\nB 2\nC 3"
)

check(
    "Heap High collision policy",
    run(module, "1 3 A 1 B 1 C 3")
    == "B 1\nA 2\nC 3"
)

check(
    "Heap empty",
    run(module, "0 0") == "EMPTY"
)

check(
    "Heap ascending extraction",
    run(module, "0 3 A 9 B 1 C 4")
    == "B 1\nC 4\nA 9"
)

run(module, "0 2 A 1 A 2", code=1)
check("Heap duplicate event rejected", True)

for policy in [0, 1]:
    for _ in range(100):
        events = []
        inputs = []
        n = rng.randint(1, 26)

        for i in range(n):
            name = chr(65 + i)
            order = rng.randint(1, 30)

            inputs.extend([name, str(order)])

            if any(o == order for _, o in events):
                threshold = order if policy else order + 1

                events = [
                    (name0, o + (o >= threshold))
                    for name0, o in events
                ]

                order = threshold

            events.append((name, order))

        events.sort(key=lambda item: item[1])

        output = run(
            module,
            f"{policy} {n} " + " ".join(inputs)
        )

        expected = "\n".join(
            f"{name} {order}"
            for name, order in events
        )

        assert output == expected

check("Heap 200 seeded policy cases", True)

# ------------------------------------------------------------
# DIJKSTRA
# ------------------------------------------------------------

module = "05-network-routing"

edges = [
    (0, 5, 5), (0, 6, 12),
    (1, 5, 4), (1, 7, 8),
    (2, 6, 3), (2, 7, 7),
    (3, 6, 10), (3, 7, 2),
    (4, 5, 15), (4, 7, 4),
    (5, 6, 6), (6, 7, 1),
    (5, 7, 9)
]

edge_text = "\n".join(
    " ".join(map(str, e))
    for e in edges
)

for source, target, distance in [
    (0, 4, 16),
    (1, 3, 10),
    (2, 0, 14)
]:
    output = run(
        module,
        f"8 13 {source} {target}\n{edge_text}\n"
    )

    lines = output.splitlines()

    assert lines[0] == f"DISTANCE: {distance}"

    path = list(map(int, lines[1].split()[1:]))

    assert path[0] == source
    assert path[-1] == target

    weights = {}

    for u, v, w in edges:
        weights[u, v] = w
        weights[v, u] = w

    assert sum(
        weights[u, v]
        for u, v in zip(path, path[1:])
    ) == distance

    check(
        f"Dijkstra original network {source}->{target}",
        True
    )

check(
    "Dijkstra unreachable target",
    run(module, "2 0 0 1") == "UNREACHABLE"
)

check(
    "Dijkstra source equals target",
    run(module, "1 0 0 0")
    == "DISTANCE: 0\nPATH: 0"
)

run(module, "2 1 0 1 0 1 -1", code=1)
check("Dijkstra negative weight rejected", True)

# ------------------------------------------------------------
# FLOYD-WARSHALL
# ------------------------------------------------------------

module = "06-floyd-warshall"

check(
    "Floyd-Warshall indirect shorter path",
    run(module, "3 3 0 1 4 1 2 2 0 2 9")
    == "0 4 6\nINF 0 2\nINF INF 0"
)

check(
    "Floyd-Warshall negative edge",
    run(module, "3 2 0 1 4 1 2 -2")
    == "0 4 2\nINF 0 -2\nINF INF 0"
)

check(
    "Floyd-Warshall negative cycle",
    run(module, "2 2 0 1 -2 1 0 1", code=2)
    == "NEGATIVE CYCLE"
)

check(
    "Floyd-Warshall isolated vertex",
    run(module, "1 0") == "0"
)

# ------------------------------------------------------------
# CROSS-ALGORITHM VERIFICATION
# ------------------------------------------------------------

for _ in range(20):
    n = rng.randint(2, 7)
    edges = []

    for i in range(n):
        for j in range(i + 1, n):
            if rng.random() < 0.5:
                edges.append(
                    (i, j, rng.randint(0, 20))
                )

    directed = edges + [
        (v, u, w) for u, v, w in edges
    ]

    text = " ".join(
        str(x)
        for e in directed
        for x in e
    )

    matrix = run(
        "06-floyd-warshall",
        f"{n} {len(directed)} {text}"
    ).splitlines()

    text = " ".join(
        str(x)
        for e in edges
        for x in e
    )

    for i in range(n):
        for j in range(n):
            expected = matrix[i].split()[j]

            actual = run(
                "05-network-routing",
                f"{n} {len(edges)} {i} {j} {text}"
            )

            if expected == "INF":
                assert actual == "UNREACHABLE"
            else:
                assert actual.splitlines()[0] == (
                    f"DISTANCE: {expected}"
                )

check("20 seeded graph cross-checks", True)

# ------------------------------------------------------------
# FINAL REPORT
# ------------------------------------------------------------

print()
print("TEST GROUPS PASSED:", checks)
print("ALL SOFTWARE TESTS PASSED")
