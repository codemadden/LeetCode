# 1131. Maximum of Absolute Value Expression

[Read the problem statement](PROBLEM.md).

<!-- Algorithms: Sign enumeration; Tracking extrema -->
<!-- Data structures: Array -->
<!-- Time complexity: O(n) -->

## Approach

Checking all pairs repeats the same work. Can each index get a score on its own? For any difference `d`, the absolute value is the larger of `d` and `-d`. Apply that choice independently to each of the three differences.

For a fixed set of signs, the expression becomes the difference between two scores. Swapping the pair reverses all three signs and preserves the available score differences when maximizing over all ordered pairs. So it is enough to use `+i` in the score and try the four sign combinations for the array values.

## Walkthrough

In the first example, the `(+1, +1)` pass uses `arr1[i] + arr2[i] + i`.

| Index | Score |
| --- | ---: |
| 0 | 0 |
| 1 | 7 |
| 2 | 10 |
| 3 | 13 |

The highest and lowest scores differ by 13. The original expression for indices 3 and 0 gives `3 + 7 + 3 = 13`. The other three sign choices give score ranges of 3, 7, and 7, so 13 is the maximum.

## Why it works

For signs `a` and `b` chosen from `{-1, +1}`, define `f(i) = a * arr1[i] + b * arr2[i] + i`. The corresponding signed expression is `f(i) - f(j)`. Its maximum is attained by taking an index with the largest score and an index with the smallest score.

Every signed expression is bounded above by the original sum of absolute values for its pair. For a pair attaining the answer, order its indices so that `i >= j`. Then `i - j` already equals `|i - j|`. Choosing each of the other two signs to match its difference recovers the full absolute-value sum. Thus at least one of the four ranges attains the answer, and none can exceed it.

## Complexity and trade-offs

For arrays of length `n`, the submission makes four passes for O(n) time. It uses O(1) auxiliary space because the sign table and the number of extrema are fixed. It computes scores as it visits each element, so there is no temporary array of scores.

A direct pair scan takes O(n²) time. The four-pass version trades that search for a fixed amount of arithmetic per index. Under the given limits, even the largest possible result, `4,039,999`, fits in a 32-bit signed integer.

## Why these solutions

- [C++](solutions/solution.cpp) makes the four sign choices explicit and uses the same scan for each. Reading the arrays by reference avoids copying them, and keeping just the extrema shows why the individual scores can be discarded after each step.

## Validation

From the repository root with GCC available as `g++`:

```sh
(
  check_dir=$(mktemp -d) || exit 1
  trap 'rm -rf -- "$check_dir"' EXIT
  g++ -std=c++17 -Wall -Wextra -Werror \
    problems/1001-1500/1131-maximum-of-absolute-value-expression/validate.cpp -o "$check_dir/check" &&
    "$check_dir/check"
)
```

The [local check](validate.cpp) passed four targeted cases, including both examples and a case reaching the length and value limits. It also matched a direct pairwise reference on all 810 pairs of arrays of lengths two or three over `{-1, 0, 1}`.

The supplied LeetCode result reports **21 of 21 cases passed**, **0 ms** runtime, and **28.38 MB** memory for this submission. The local check verifies results on the cases above and includes no timing or memory measurements.
