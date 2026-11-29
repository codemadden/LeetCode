# 647. Palindromic Substrings

[Read the problem statement](PROBLEM.md).

<!-- Algorithms: Center expansion; Two pointers -->
<!-- Data structures: None beyond the inputs -->
<!-- Time complexity: O(n²) worst case -->

## Approach

What happens if you put matching characters on either side of a palindrome? You get a longer palindrome with the same center. Start at each character for odd lengths and each gap between adjacent characters for even lengths. Expand outward, counting a substring each time the endpoints match.

## Walkthrough

In `aaa`, the two occurrences of `aa` count separately because their indices differ. The table uses zero-based indices.

| Center | Substrings counted | Count |
| --- | --- | --- |
| Index 0 | `[0, 0]` | 1 |
| Gap after index 0 | `[0, 1]` | 1 |
| Index 1 | `[1, 1]`, `[0, 2]` | 2 |
| Gap after index 1 | `[1, 2]` | 1 |
| Index 2 | `[2, 2]` | 1 |

The six matches include three single characters, two pairs, and the whole string. The submission also checks the gap after the final character, where the right endpoint is already out of bounds and the expansion counts zero.

## Why it works

The first successful check at a center gives a single character or a matching pair. Each further match wraps the palindrome already found in two equal characters. A mismatch stays inside any wider substring with that center, so expansion can stop there.

Every palindromic substring has exactly one center and one distance from that center to its endpoints. The scan visits both kinds of centers, and all inner pairs of a palindrome match, so its expansion reaches those endpoints and counts it exactly once.

## Complexity and trade-offs

For a string of length `n`, there are O(n) centers and up to O(n) checks per center. Worst-case time is O(n²), reached when every character is the same. Expansion uses O(1) auxiliary space. The submitted entry point takes its string by value, so passing an lvalue also costs O(n) time and space for the copy.

Checking each substring independently can take O(n³) time. Center expansion reuses the fact that the interior is already a palindrome, so each expansion needs just one new character comparison.

## Why these solutions

- [C++](solutions/solution.cpp) uses the same helper for both center types. The initial indices determine whether it starts with a character or a gap. The helper takes the string by reference, so expanding around each center adds no string copies.

## Validation

From the repository root with GCC available as `g++`:

```sh
(
  check_dir=$(mktemp -d) || exit 1
  trap 'rm -rf -- "$check_dir"' EXIT
  g++ -std=c++17 -Wall -Wextra \
    problems/0501-1000/0647-palindromic-substrings/validate.cpp -o "$check_dir/check" &&
    "$check_dir/check"
)
```

The [local check](validate.cpp) passed five targeted cases, including both examples and a 1,000-character repeated input, plus 510 comparisons against a brute-force reference on all nonempty strings of length up to eight over `a` and `b`. GCC reported a signed/unsigned comparison warning for `right < s.size()`.

The supplied LeetCode result reports **132 of 132 cases passed**, **2 ms** runtime, and **8.70 MB** memory for this submission. The local check measures correctness on the cases above.
