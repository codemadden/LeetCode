# LeetCode

This repo collects selected LeetCode practice submissions and notes on the algorithms, correctness, and implementation trade-offs. I use it to revisit problems and share the reasoning behind the solutions.

## How to use this repo

Browse [`problems/`](problems/) by problem number. Entries are grouped in ranges of 500, such as `0001-0500` and `0501-1000`. Range and problem numbers are zero-padded for sorting.

- **`PROBLEM.md`** links to the source and documents the statement, examples, constraints, and follow-up where available. Start here if you want to try the problem yourself.
- **`README.md`** helps you reconstruct the approach. It explains the observation that makes the solution work, walks through an example, and calls out the trade-offs and easy-to-miss details. The **Why these solutions** section explains what each implementation teaches.
- **`solutions/`** contains the selected submissions so you can trace the code and compare implementations.

Browse the [generated problem index](problems/INDEX.md) by difficulty, language, algorithm, data structure, time complexity, or validation coverage.

## Validation

GitHub Actions runs the local harnesses on pull requests and pushes to `main`. To run the same checks from the repository root on Linux, install Python 3, a C and C++ compiler (`cc` and `g++`), Go, and Rust, then run:

```sh
python3 -B scripts/validate.py
python3 -B scripts/generate_index.py --check
```

Regenerate the index with `python3 -B scripts/generate_index.py` after updating solution metadata or adding an entry. The harnesses check correctness on their listed cases. Memory sanitizer checks are a future step, particularly for the C submission whose allocation leaks are documented in the Two Sum guide.

## License

The [MIT license](LICENSE) applies to my original code and notes. Reproduced problem text is attributed to LeetCode in the problem document.
