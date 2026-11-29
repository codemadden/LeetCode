# 2. Add Two Numbers

[Read the problem statement](PROBLEM.md).

<!-- Algorithms: Digit-by-digit addition -->
<!-- Data structures: Linked list -->
<!-- Time complexity: O(max(m, n)) -->

## Approach

Which digit do you add first on paper? The ones digit. Each list starts there, so walking both lists forward follows the order in which carries travel.

At each position, add the two digits and the carry from the previous position. An exhausted list contributes zero. Append the remainder after dividing by 10 and carry the integer quotient into the next position. Continue while either list has digits left or a carry remains.

## Walkthrough

Add `[9, 9]` and `[1]`, which represent 99 and 1.

| Position | First digit | Second digit | Carry in | Total | Digit appended | Carry out |
| --- | --- | --- | --- | --- | --- | --- |
| Ones | 9 | 1 | 0 | 10 | 0 | 1 |
| Tens | 9 | 0 (exhausted) | 1 | 10 | 0 | 1 |
| Hundreds | 0 (exhausted) | 0 (exhausted) | 1 | 1 | 1 | 0 |

The output is `[0, 0, 1]`. The final step writes the hundreds digit after both inputs are exhausted.

## Why it works

After processing `k` positions, the output holds the low `k` digits of the sum, and the carry is the amount to add at position `k`. This starts true at position zero with an empty output and no carry.

For each column, the remainder is the digit at that position and the quotient is exactly the amount that belongs in the next column. Since the largest column total is `9 + 9 + 1 = 19`, the carry is always 0 or 1. When both inputs are exhausted and the carry is zero, every digit of the sum has been written.

## Complexity and trade-offs

For lists of lengths `m` and `n`, the iterative approach takes O(max(m, n)) time and O(1) auxiliary space excluding the output. If it builds a new list, the output has at most `max(m, n) + 1` nodes.

Adding one column at a time keeps the largest intermediate total at 19. Converting each whole input to a fixed-width integer can overflow because the lists can hold up to 100 digits.

## Why these solutions

- [C++](solutions/solution.cpp) shows how to build a list with one append rule. The stack-allocated sentinel gives `current` a node to point to even before the first digit is written. Every iteration then appends through `current->next`, including the first. Returning `dummy.next` skips the sentinel and leaves the heap-allocated result for the caller to own.
- The condition `l1 || l2 || carry` mirrors the three reasons to keep going. It handles equal or unequal input lengths and the final carry with the same loop. Advancing the local input pointers leaves the input nodes untouched.

## Validation

From the repository root with GCC available as `g++`:

```sh
(
  check_dir=$(mktemp -d) || exit 1
  trap 'rm -rf -- "$check_dir"' EXIT
  g++ -std=c++17 -Wall -Wextra -Werror \
    problems/0001-0500/0002-add-two-numbers/validate.cpp -o "$check_dir/check" &&
    "$check_dir/check"
)
```

The [local check](validate.cpp) supplies LeetCode's `ListNode` type and runs the stored submission. All six cases passed, covering the three official examples, the walkthrough, a longer second list, and a carry that takes a 100-digit input to 101 output digits.

The submission result on LeetCode reported **0 ms** runtime and **77.3 MB** memory. Those are platform-reported figures from one submission. The local check verifies returned digits and list length.
