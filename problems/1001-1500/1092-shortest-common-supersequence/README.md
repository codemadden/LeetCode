# 1092. Shortest Common Supersequence

[Read the problem statement](PROBLEM.md).

<!-- Algorithms: Dynamic programming; Backtracking; Longest common subsequence -->
<!-- Data structures: 2D table -->
<!-- Time complexity: O(mn) -->

## Approach

Concatenating the inputs gives a common supersequence. Where can we save characters? When the same output position serves both inputs. Those shared characters have to appear in order in both strings, so the most we can share is the length of their longest common subsequence (LCS).

Build a table where `dp[i][j]` is the LCS length of the first `i` characters of `str1` and the first `j` of `str2`. An empty prefix has zero overlap. Matching last characters add one to the diagonal entry. Otherwise, take the larger entry obtained by dropping a last character from either prefix.

Walk backward from the full prefixes. Emit a match once and consume it from both. On a mismatch, emit the last character from whichever prefix can shrink while preserving the larger LCS length. When one prefix runs out, emit the rest of the other. Reverse the result because the walk builds it from the end.

## Walkthrough

With `str1 = "abac"` and `str2 = "cab"`, the last characters are `c` and `b`.

| Prefixes before the step | Character emitted | Why |
| --- | --- | --- |
| `abac`, `cab` | `c` | Dropping `c` preserves an overlap of 2. Dropping `b` leaves 1. |
| `aba`, `cab` | `a` | Dropping the final `a` preserves the shared `ab`. |
| `ab`, `cab` | `b` | Both prefixes end in `b`. |
| `a`, `ca` | `a` | Both prefixes end in `a`. |
| Empty, `c` | `c` | Only the second prefix has a character left. |

The backward walk emits `c a b a c`, which happens to read the same after reversal. With `"ab"` and `"ac"`, the walk emits `"cba"` and the reversal returns `"abc"`.

## Why it works

Every step emits at least one input character. Because each input is consumed from right to left and the final string is reversed, the result preserves the order of both inputs.

In any common supersequence, the positions shared by the two input embeddings form a common subsequence. At most `dp[m][n]` positions can be shared, so the result needs at least `m + n - dp[m][n]` characters. The backtrack decreases the table value by one for each shared character and preserves it on each mismatch. When a prefix is empty the table value is zero, so the backtrack shares exactly `dp[m][n]` positions and reaches that lower bound.

## Complexity and trade-offs

For input lengths `m` and `n`, filling the table takes O(mn) time and O(mn) auxiliary space. The backtrack and reversal add O(m + n) time. The result and any copies of the by-value inputs take O(m + n) space. Keeping the full table lets the code inspect both predecessor entries during reconstruction. Rolling rows alone would provide the overlap length without keeping those decisions available.

## Why these solutions

- [C++](solutions/solution.cpp) separates the overlap calculation from reconstruction. The strict comparison on a mismatch means a tie consumes the second input's last character. Either predecessor preserves the same overlap on a tie, so that choice can change the returned string while leaving its length optimal.

## Validation

From the repository root with GCC available as `g++`:

```sh
(
  check_dir=$(mktemp -d) || exit 1
  trap 'rm -rf -- "$check_dir"' EXIT
  g++ -std=c++17 -Wall -Wextra -Werror \
    problems/1001-1500/1092-shortest-common-supersequence/validate.cpp \
    -o "$check_dir/check" &&
    "$check_dir/check"
)
```

The [local check](validate.cpp) verifies that both inputs are subsequences of the output and that its length is minimal. Five targeted cases cover both official examples, a tie, and two pairs of 1,000-character inputs. It also compares the output length with a direct recursive reference for all 900 pairs of nonempty strings of length up to four over `a` and `b`.

The supplied LeetCode result reports **50 of 50 cases passed**, **24 ms** runtime, and **26.70 MB** memory. The local check evaluates correctness on the listed inputs and includes no time or memory measurements.
