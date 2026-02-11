# General Stress-Testing Harness

This repo is a template for stress testing any competitive-programming task: you write a fast solution and a slow-but-obviously-correct brute, generate random tests, and stop at the first mismatch.

## How the pieces fit
- [solution.cpp](solution.cpp): your optimized implementation for the task you are debugging.
- [brute.cpp](brute.cpp): a simple, trusted reference solution (may be slower).
- [gen.cpp](gen.cpp): input generator; customize it to emit random or edge-case inputs for your current problem. Accepts an optional seed argument for reproducibility (`gen <seed>`).
- [tester.py](tester.py): orchestrates the loop: compile all binaries, generate inputs, run solution vs. brute, and report the first difference. Overwrites [input.txt](input.txt) with the latest generated case. Detailed walkthrough in [tester_notes.md](tester_notes.md).
- [gen_notes.md](gen_notes.md): documentation for the reusable RNG helpers inside gen.cpp (no main() intuition, just the building blocks).
- [gen_approach.md](gen_approach.md): broader notes on designing generators and edge cases.
- [gen_tree.cpp](gen_tree.cpp) and [gen_tree2.cpp](gen_tree2.cpp): standalone tree generators you can reuse when the problem needs random trees.
- [info.txt](info.txt): legacy task notes; keep or replace with your current problem statement.
- [LICENSE](LICENSE): MIT license.

## Quick start (Windows, g++ + Python 3)
1) Install a C++17 compiler (`g++`) and Python 3.
2) Run the harness:
   ```bash
   python tester.py
   ```
   - Compiles [solution.cpp](solution.cpp), [brute.cpp](brute.cpp), and [gen.cpp](gen.cpp) with `-std=c++17 -O2`.
   - For each seed, generates an input, runs both binaries, compares outputs (whitespace-agnostic), and stops on the first mismatch with the failing case echoed from [input.txt](input.txt).

## Customizing for your problem
- Edit [gen.cpp](gen.cpp) to emit inputs that match your statement (sizes, distributions, special edge cases). Pass a seed to reproduce a specific case:
  ```bash
  gen 123 > input.txt
  solution < input.txt
  brute < input.txt
  ```
- Keep the brute simple and obviously correct; speed is secondary.
- If you need to skip early seeds or cap runs, tweak `START_SEED` and `MAX_TESTS` in [tester.py](tester.py).

## Tips
- When a mismatch appears, inspect [input.txt](input.txt) along with both outputs printed by the tester.
- Use the tree generators directly when the task needs random trees; otherwise ignore them.
- Recompile happens automatically each run; fix compile errors before rerunning.

## License
MIT — see [LICENSE](LICENSE).
