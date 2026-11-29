# 692. Top K Frequent Words

[Read the problem statement](PROBLEM.md).

<!-- Algorithms: Frequency counting; Sorting -->
<!-- Data structures: Hash table; Array -->
<!-- Time complexity: O(n + u log u) expected (u distinct words) -->

## Approach

What makes one word rank ahead of another? Its count comes first, and alphabetical order breaks ties. Count the words with `Counter`, then sort the distinct words by the tuple `(-freq[w], w)`. Python compares tuple elements from left to right. The negative count gives higher frequencies smaller keys, while the word itself keeps ties in alphabetical order.

## Walkthrough

For `["b", "a", "c", "b", "a", "c"]` and `k = 2`, all three words appear twice.

| Word | Count | Sort key |
| --- | ---: | --- |
| `b` | 2 | `(-2, "b")` |
| `a` | 2 | `(-2, "a")` |
| `c` | 2 | `(-2, "c")` |

Sorting gives `["a", "b", "c"]`. Taking the first two gives `["a", "b"]`, even though `b` appears first in the input.

## Why it works

The counter gives each distinct word its total number of occurrences. If one word occurs more often, its negative count is smaller. When two counts match, the second element of the tuple puts the alphabetically earlier word first. The sorted list therefore follows both ranking rules, and its first `k` elements are exactly the requested words.

## Complexity and trade-offs

With `n` input words and `u` distinct words, counting takes O(n) expected time under the usual hash-table assumption. Sorting takes O(u log u) time and the slice takes O(k) time. Extra space is O(u), including the counts, sorted list, and output since `k <= u`. Word lengths are bounded by 10, so hashing and comparing words are treated as constant-time operations here.

This submission sorts all distinct words. A size-`k` heap can reduce the ranking work when `k` is much smaller than `u`, at the cost of maintaining a heap whose root is the worst retained word and then putting the selected words in output order.

## Why these solutions

- [Python](solutions/solution.py) puts both ranking rules in one sort key. Negating just the count is the detail to carry forward. Reversing the whole tuple order would also reverse alphabetical ties.

## Validation

From the repository root with Python 3.9 or later:

```sh
python3 problems/0501-1000/0692-top-k-frequent-words/validate.py
```

The [local check](validate.py) passed five targeted cases, including both official examples, a tie at the cutoff, and the endpoints for `k`. It also passed 903 reference comparisons covering every array of one to five words drawn from `a`, `b`, and `aa`, for every valid `k`.

The supplied LeetCode result reports **111 of 111 cases passed**, **1 ms** runtime, and **17.70 MB** memory for this submission. The local check verifies output values and ordering without measuring runtime or memory.
