# 3. Longest Substring Without Repeating Characters

[Read the problem statement](PROBLEM.md).

<!-- Algorithms: Sliding window -->
<!-- Data structures: Hash table -->
<!-- Time complexity: O(n) expected -->

## Approach

A substring is a contiguous run of characters. Suppose the current run has no duplicates and the next character repeats one already inside it. Where can the new run start? At the earliest, just after the previous copy.

Track the current window's left edge and the most recent index of each character. As the right edge advances, jump the left edge past a duplicate only if its previous index is inside the window. Record the new index and update the longest length.

## Walkthrough

The last character of `abba` shows why the check against `left` matters.

| Right index | Character | Previous index | Left after processing | Window | Best length |
| --- | --- | --- | --- | --- | --- |
| 0 | a | — | 0 | a | 1 |
| 1 | b | — | 0 | ab | 2 |
| 2 | b | 1 | 2 | b | 2 |
| 3 | a | 0 | 2 | ba | 2 |

At index 3, the earlier `a` is outside the window. Moving `left` to 1 would count `bba`, which contains a duplicate.

## Why it works

After each step, the window is the longest duplicate-free substring ending at the current right index. Initially the window is empty. When a character is appended, a duplicate can only come from that character, because the previous window was already duplicate-free.

If its previous occurrence is inside the window, any start at or before that occurrence includes both copies. Moving just past it removes the duplicate and keeps the longest valid suffix. Otherwise, the existing left edge still works. An earlier start would include a duplicate already present before the append. Taking the maximum over all right endpoints therefore covers every possible ending position.

## Complexity and trade-offs

For an input of length `n` with `d` distinct characters, the submission uses O(n) expected time assuming average constant-time hash operations and O(d) auxiliary space. The map keeps indices for characters that have left the window, so its size tracks distinct characters in the whole input. Since the keys are `char`, it is also bounded by the size of the byte alphabet on the target platform.

An array indexed by unsigned byte value could replace the map when the input is byte-oriented. It would trade hashing for direct indexing and reserve space for the whole byte alphabet up front.

## Why these solutions

- [C++](solutions/solution.cpp) makes the boundary jump explicit. Storing the most recent index lets the code move directly past a duplicate, and the `lastSeen[c] >= left` guard keeps an old occurrence from pulling the window backward. The submission uses `count` and then `operator[]` to check and read the index. A `find` call could supply both the presence check and the saved index.

## Validation

From the repository root with GCC available as `g++`:

```sh
(
  check_dir=$(mktemp -d) || exit 1
  trap 'rm -rf -- "$check_dir"' EXIT
  g++ -std=c++17 -Wall -Wextra -Werror \
    problems/0001-0500/0003-longest-substring-without-repeating-characters/validate.cpp \
    -o "$check_dir/check" &&
    "$check_dir/check"
)
```

The [local check](validate.cpp) covers the three official examples, `abba`, and a 100,000-character repeated input. It also compares the submission with a brute-force reference on all 5,461 strings of length 0 through 6 over `a`, `b`, space, and `!`.

The supplied LeetCode result reports **988 of 988 cases passed**, **11 ms** runtime, and **11.62 MB** memory. These are figures from that submission. The local check verifies results without measuring runtime or memory.
