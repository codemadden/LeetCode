# 1. Two Sum

[Read the problem statement, examples, constraints, and follow-up](PROBLEM.md).

## From pairs to complements

Trying every pair takes O(n²) time. Once you pick a number, the target tells you exactly which other number you need. For a target of 9 and a current number of 7, look for 2. A hash map lets you look up that complement among the numbers you have already seen and recover its original index.

Check the map before inserting the current number. In `[3,3]` with target 6, the first 3 goes into the map at index 0. The second 3 finds it and returns `[0, 1]`. That order prevents an element from matching itself.

The one-pass hash-map approach takes O(n) expected time with well-distributed hashes. The library-backed versions use up to O(n) extra space. The C version sets aside 20,011 slots up front. If many keys collide, its linear probing can take longer.

## Why these solutions

- [Python](solutions/solution.py) is a short first read. Follow `enumerate` to see where the index comes from, then trace the dictionary lookup and insertion.
- [Go](solutions/solution.go) uses `j, ok := seen[complement]` to read the index and check whether it exists in one lookup. A stored index of zero is a valid match.
- [Rust](solutions/solution.rs) handles the same lookup by matching `Some(&j)`. Notice that `enumerate` produces `usize` indices and the return type calls for `i32`.
- [C++](solutions/solution.cpp) shows the standard-library approach with `unordered_map`. Compare its presence check with Go and Rust. It calls `count` before using `operator[]` to retrieve the index.
- [C](solutions/solution.c) exposes what the library maps handle for you. Trace two distinct keys that hash to the same slot and watch how linear probing finds the next slot. This submission leaves its allocated hash table and map unfreed. The caller's `free` on the returned indices only releases the result array.
