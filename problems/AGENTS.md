## Repository purpose
This repo documents selected LeetCode solutions and the reasoning behind them. Write for readers at any skill level, including the owner revisiting a problem later. Treat personal progress figures and account details as private context unless the owner explicitly asks to publish them.

## Start here

- Read the [root README](../README.md), the [problem template](_template/README.md), and the [Two Sum guide](0001-0500/0001-two-sum/README.md). The template sets the format, and Two Sum shows what a completed entry looks like.
- Check the working tree, current branch, and latest known `origin/main` before editing. Check for a newer merged layout when GitHub is reachable. Preserve unrelated changes.

## Problem folders

Group problems into inclusive ranges of 500 starting at 1. Zero-pad each range endpoint and problem number to at least four digits. Use the problem ID to pick its single range. Create the range folder when adding its first entry. Copy `problems/_template/` into that range using `<problem-number>-<slug>/`, such as `problems/0001-0500/0001-two-sum/`. Fill in both documents, keep the guide headings in the given order, and remove the placeholder comments and `solutions/.gitkeep` once the code is added. Apply future template changes to new entries. Revisit existing guides when the owner asks or when correcting a concrete error.

- Put the problem statement, examples, constraints, follow-up, and source link in `PROBLEM.md`.
- Use the owner's supplied submissions as the source of truth. Put the selected submissions in `solutions/` and preserve their executable code unless asked to revise it.
- Start each solution file with two comment lines, `Difficulty: <level>` and `Topics: <comma-separated list>`, using the language's comment syntax. Use the LeetCode problem's difficulty and algorithm or data-structure topic tags. Use the same metadata for every implementation of that problem.
- Every solution should include a few short, technically accurate comments where intent matters. Explain what state represents, why a guard or step exists, or how an edge case is handled. Preserve existing useful comments and skip narration of obvious syntax.
- Use the folder's `README.md` as a reader's guide. Link to the problem and each included solution, explain how to arrive at the approach, and include a **Why these solutions** section that points out what readers can learn from each implementation.

## Writing a problem guide

Write for someone solving the problem for the first time or returning after forgetting the approach. Teach at least one idea readers can apply to another problem. Give them enough context to reconstruct the approach later.

- Start with the question that leads to the key observation. When a baseline helps, explain what work it repeats and how the chosen approach avoids that work.
- Define unfamiliar terms when they first matter. Trace a small example through the important decisions. Include an edge case when it shows why the order of operations, invariant, or data structure matters.
- Explain why the approach returns a valid answer. Tie the explanation to what the code checks or maintains.
- Give the time and space complexity with the assumptions that affect it. Mention a trade-off or pitfall when it helps readers apply the approach elsewhere.
- In **Why these solutions**, link to each included submission and point to a concrete detail worth tracing, such as a lookup idiom, a different algorithm, or a responsibility that a library usually handles. Explain the shared reasoning once. Include the owner's reasons for choosing a submission when provided.
- In **Validation**, report which versions ran, which cases passed, and any known defects or untested paths that affect reuse. Attribute platform acceptance to submission records when available, and include rerun commands for reproducible checks. Separate complexity analysis from measured performance and give the setup and workload for any benchmark claim.

## Automation

- Fill in the guide's hidden `Algorithms`, `Data structures`, and `Time complexity` fields with details about the stored implementations. Separate entries with semicolons. Keep the fields consistent with the guide's explanations.
- Put a runnable harness beside the guide for each solution language. CI discovers `validate.py`, `validate.c`, `validate.cpp`, `validate_test.go`, and `validate.rs`. A shared harness declares its languages on the first line with a `Validates:` comment, as in Two Sum's Python/C validator.
- Run `python3 -B scripts/validate.py` and regenerate the index with `python3 -B scripts/generate_index.py`. Commit the generated index with the changes that affect it.

## Before handing off

- Check that the walkthrough matches the submitted code and that links to the problem and solutions resolve. Run the documented checks that are available and report any that could not run.
- When asked to publish, report what happened and give the branch, commit, or PR as applicable. Confirm the PR exists before reporting it as opened. Label a compare link as a link to the creation form.
