## Repository purpose
This repo documents selected LeetCode solutions and the reasoning behind them. Write for readers at any skill level, including the owner revisiting a problem later. Treat personal progress figures and account details as private context unless the owner explicitly asks to publish them.

## Problem folders

Copy `problems/_template/` into a numbered folder under `problems/`, such as `problems/0001-two-sum/`. Fill in both documents, keep the guide headings in the given order, and remove the placeholder comments and `solutions/.gitkeep` once the code is added. Use Two Sum as the reference example. Apply future template changes to new entries unless asked to update an existing guide.

- Put the problem statement, examples, constraints, follow-up, and source link in `PROBLEM.md`.
- Put the selected submissions in `solutions/`. Preserve submitted code unless asked to revise it.
- Use the folder's `README.md` as a reader's guide. Link to the problem and each included solution, explain how to arrive at the approach, and include a **Why these solutions** section that points out what readers can learn from each implementation.

## Writing a problem guide

Write for someone solving the problem for the first time or returning after forgetting the approach. The guide should leave them able to explain the reasoning and reconstruct the solution from memory.

- Start with the question that leads to the key observation. When a baseline helps, explain what work it repeats and how the chosen approach avoids that work.
- Define unfamiliar terms when they first matter. Trace a small example through the important decisions. Include an edge case when it shows why the order of operations, invariant, or data structure matters.
- Explain why the approach returns a valid answer. Tie the explanation to what the code checks or maintains.
- Give the time and space complexity with the assumptions that affect it. Mention a trade-off or pitfall when it helps readers apply the approach elsewhere.
- In **Why these solutions**, link to each included submission and point to a concrete detail worth tracing, such as a lookup idiom, a different algorithm, or a responsibility that a library usually handles. Explain the shared reasoning once.
- In **Validation**, report which versions ran, which cases passed, and any known defects or untested paths that affect reuse. Attribute platform acceptance to submission records. Separate complexity analysis from measured performance and give the setup and workload for any benchmark claim.
- Before publishing, check that the walkthrough matches the submitted code and that links to the problem and solutions resolve.
