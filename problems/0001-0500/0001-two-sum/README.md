# 1. Two Sum

[Read the problem statement](PROBLEM.md).

<!-- Algorithms: Complement lookup -->
<!-- Data structures: Hash table -->
<!-- Time complexity: O(n) expected (C++, Go, Python, Rust); O(m + n) expected, O(m + n²) worst case (C, table capacity m) -->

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

Sorting value–index pairs and scanning with two pointers is another option. With an O(n log n) sort, this takes O(n log n) time and O(n) extra space for the value–index pairs. The map gets expected linear time and can return as soon as the second value in a pair arrives.

The C version initializes a table of `m = 20,011` slots and uses linear probing, which checks consecutive slots after a collision. Its expected time is O(m + n) when keys are well distributed and the load stays well below capacity. It allocates O(m) extra space per call. A cluster can force a lookup or insertion to scan O(n) occupied slots, giving a worst-case total of O(m + n²). For example, `1` and `20012` hash to the same slot.

## Why these solutions

I picked languages I enjoy working in, especially C and Python. They give me two ways to study efficiency in the same algorithm. Python keeps the code close to the reasoning. C exposes the allocation and probing behind each lookup.

- [Python](solutions/solution.py) is where I'd start when revisiting the idea. `enumerate` makes the original index available without a separate counter. The dictionary grows with the values seen so far, although its entries and Python integer objects have their own overhead.
- [C](solutions/solution.c) lets me see exactly what I allocate and what happens after a collision. The backing array holds 20,011 entries with two `int` fields each. That's about 156 KiB on a platform with 4-byte integers and 8-byte entries, before allocator overhead and the map and result allocations. With `[1, 20012, 8]` and target `20020`, the first two values land at the same initial slot. Looking up `20012` when the scan reaches `8` has to advance one slot to find index `1`. The submission does not check for allocation failure. It leaks the map and table on every call and leaks the result array if no pair is found.
- [C++](solutions/solution.cpp) is a direct comparison with C. `unordered_map` handles storage lifetime and collisions. The submission checks with `count` and then looks up a hit again with `operator[]`. A single `find` could combine those operations.
- [Go](solutions/solution.go) shows how one map lookup can return both the stored index and a presence flag. That flag distinguishes a missing key from a valid index of zero.
- [Rust](solutions/solution.rs) uses `Some(&j)` to handle a successful lookup and unpack the borrowed index. The `usize` to `i32` conversion is safe under the problem's input length limit.

The efficiency discussion uses complexity and the allocations and lookups visible in the code. It includes no runtime or peak-memory benchmarks.

## Validation

From the repository root on Linux with Python 3 and a C compiler available as `cc`:

```sh
python3 problems/0001-0500/0001-two-sum/validate.py
```

[The check](validate.py) runs the submitted Python and C implementations on the three original examples plus three cases covering negative values, a C hash collision, and the input bounds. It checks returned indices and frees each C result. The C submission's internal allocations are still leaked as described above.

Python and C passed all six cases on Linux. These checks exercise returned indices on those inputs. They do not measure memory use or test for leaks.

The repository-wide command `python3 -B scripts/validate.py` also runs C++, Go, and Rust on five cases each, including the three original examples, negative values, and a value-boundary case. GCC reports a signed/unsigned comparison warning in the C++ loop. The author's LeetCode submission history reports an accepted submission for each language.
