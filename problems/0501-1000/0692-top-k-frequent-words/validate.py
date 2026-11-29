from itertools import product
from pathlib import Path
from runpy import run_path


def reference(words, k):
    # Stable sorting preserves alphabetical order within each frequency.
    alphabetical = sorted(set(words))
    return sorted(alphabetical, key=words.count, reverse=True)[:k]


def main():
    path = Path(__file__).resolve().parent / "solutions" / "solution.py"
    solve = run_path(str(path))["Solution"]().topKFrequent
    cases = [
        (["i", "love", "leetcode", "i", "love", "coding"], 2, ["i", "love"]),
        (["the", "day", "is", "sunny", "the", "the", "the", "sunny", "is", "is"],
         4, ["the", "is", "sunny", "day"]),
        (["b", "a", "c", "b", "a", "c"], 2, ["a", "b"]),
        (["a", "b", "b"], 1, ["b"]),
        (["aa", "a", "ab"], 3, ["a", "aa", "ab"]),
    ]
    for words, k, expected in cases:
        actual = solve(words, k)
        if actual != expected:
            raise AssertionError((words, k, expected, actual))

    comparisons = 0
    for length in range(1, 6):
        for words in product(("a", "b", "aa"), repeat=length):
            for k in range(1, len(set(words)) + 1):
                expected = reference(words, k)
                actual = solve(list(words), k)
                if actual != expected:
                    raise AssertionError((words, k, expected, actual))
                comparisons += 1
    print(f"Python: {len(cases)} targeted cases and {comparisons} reference comparisons passed")


if __name__ == "__main__":
    main()
