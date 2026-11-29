# 1. Two Sum

[Read the problem statement](PROBLEM.md).

## Approach

Checking every pair can take O(n²) time. Once you pick a number, the target tells you exactly what to look for. If the target is 9 and the current number is 7, its **complement** is 2. A hash map stores each previously seen value with its original index, so you can look for the complement without scanning the earlier numbers again.

For each number, look up its complement. If it exists, return the stored index and the current index. Otherwise, store the current number and index and continue.

## Walkthrough

With `nums = [3, 3]` and `target = 6`:

| Index | Number | Complement | Map before lookup | Action |
| --- | --- | --- | --- | --- |
| 0 | 3 | 3 | Empty | Store 3 at index 0 |
| 1 | 3 | 3 | 3 → 0 | Return `[0, 1]` |

The lookup happens before insertion, so the first 3 can only match a different element.

## Why it works

Before processing index `i`, the map stores an earlier index for every distinct value seen so far. A match gives two different indices, and their values sum to the target by construction. If there is no match, storing the current value preserves that property for the next step.

For any valid pair, when the scan reaches its later index, the value at its earlier index is already in the map. If a duplicate overwrote the stored index, that index is still earlier and holds the same value. The lookup therefore finds a valid pair.

## Complexity and trade-offs

Let `n` be the number of input elements. The library-backed versions take O(n) expected time assuming expected constant-time hash operations, and use O(n) extra space.

The C version initializes a table of `m = 20,011` slots and uses linear probing, which checks consecutive slots after a collision. Its expected time is O(m + n) with well-distributed keys at a low load, and it uses O(m) extra space. A cluster can force a lookup or insertion to scan O(n) occupied slots, giving a worst-case total of O(m + n²). For example, `1` and `20012` hash to the same slot.

## Why these solutions

- [Python](solutions/solution.py) is the shortest path through the idea. Follow how `enumerate` provides each original index and how the dictionary preserves it for later.
- [Go](solutions/solution.go) uses `j, ok := seen[complement]` to retrieve the index and check for presence in one lookup. The flag distinguishes a missing key from a valid index of zero.
- [Rust](solutions/solution.rs) expresses a successful lookup with the pattern `Some(&j)`. Compare the `usize` indices produced by `enumerate` with the `i32` indices required by the return type.
- [C++](solutions/solution.cpp) checks whether the key exists with `count`, then retrieves it with `operator[]`. That check matters because using `operator[]` on a missing key would insert a default value.
- [C](solutions/solution.c) makes collision handling and memory ownership visible. Follow `put` and `get` from the initial slot through the probe sequence. The submission leaks the map and table on every call and leaks the result array if no pair is found.

## Validation

All five submissions were accepted on LeetCode. C, C++, Go, and Python passed the three examples in [the problem statement](PROBLEM.md) locally. GCC reported a signed/unsigned comparison warning in the C++ loop. Rust has LeetCode acceptance only.
