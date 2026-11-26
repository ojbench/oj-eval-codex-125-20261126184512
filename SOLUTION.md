# Solution

All equality constraints define connected components. Merge their endpoints
with a disjoint-set structure, then reject if any inequality has endpoints in
the same component. A rejected inequality is impossible to satisfy because
equality is transitive. Otherwise, assigning a distinct value to each component
satisfies every constraint, proving the criterion is sufficient as well.

Variable labels are positive integers at most 10^9. Two stable 15-bit radix
passes sort the labels while retaining their original endpoint positions.
Consecutive distinct labels receive dense indices for the disjoint sets.
Union by size and path compression keep component operations efficient.

For n constraints, time is O(n alpha(n) + 2^15), and memory is O(n + 2^15).
The largest arrays together require about 94 MiB at n = 2,000,000.
Each problem is processed independently and its storage is released afterward.

## Validation

- Built successfully using the judge's `cmake .` and `make` commands.
- `python3 tests/check.py ./code`: 3,005 deterministic edge and random cases
  matched an independent graph-traversal oracle.
- A local test with 2,000,000 constraints and 4,000,000 distinct labels
  produced the expected YES in approximately 0.19 seconds.
- The sample-data directory referenced in README.md was unavailable.

The test script also exercises an empty case as an extra robustness check,
although the stated constraints require positive n.
