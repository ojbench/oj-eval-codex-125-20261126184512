"""Compare the solver with a graph-connectivity oracle on small cases."""
import random
import subprocess
import sys

rng = random.Random(1884)
cases = [[], [(1, 1, 0)], [(1, 1, 1)],
         [(1, 3, 0), (1, 2, 1), (2, 3, 1)],
         [(1, 2, 0), (2, 3, 0), (3, 1, 0)]]
for _ in range(3000):
    labels = rng.sample(range(1, 10**9 + 1), rng.randint(1, 30))
    cases.append([(rng.choice(labels), rng.choice(labels), rng.randrange(2))
                  for _ in range(rng.randint(1, 100))])

expected = []
for case in cases:
    graph = {}
    for a, b, equal in case:
        graph.setdefault(a, set())
        graph.setdefault(b, set())
        if equal:
            graph[a].add(b)
            graph[b].add(a)
    component = {}
    for vertex in graph:
        if vertex in component:
            continue
        stack = [vertex]
        component[vertex] = vertex
        while stack:
            for neighbor in graph[stack.pop()]:
                if neighbor not in component:
                    component[neighbor] = vertex
                    stack.append(neighbor)
    expected.append("YES" if all(equal or component[a] != component[b]
                                 for a, b, equal in case) else "NO")

data = str(len(cases)) + "\n" + "".join(
    str(len(case)) + "\n" + "".join(f"{a} {b} {e}\n" for a, b, e in case)
    for case in cases)
result = subprocess.run([sys.argv[1] if len(sys.argv) > 1 else "./code"],
                        input=data, text=True, capture_output=True, check=True)
assert result.stdout.split() == expected
print(f"Passed {len(cases)} cases against graph oracle")
