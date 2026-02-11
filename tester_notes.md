# tester.py workflow

This script automates the stress-testing loop: compile once per run, then repeatedly generate inputs, run both binaries, and halt on the first discrepancy.

## Key configuration variables
- `START_SEED = 1`: first seed fed to `gen`; change to skip early cases.
- `MAX_TESTS = 10000`: number of seeds to try (acts as a cap; set high for open-ended runs).

## Functions
- `compile_code()`
  - Invokes `g++ -std=c++17 -O2` to build three executables: `solution`, `brute`, and `gen` from their respective `.cpp` files.
  - Prints status; exits the script immediately if any compilation fails (non-zero return code).

- `run_test()`
  - Calls `compile_code()` first.
  - Loops `count` from `START_SEED` to `START_SEED + MAX_TESTS - 1`:
    1) **Generate input:** `os.system(f'gen {count} > input.txt')` writes the test case.
    2) **Execute binaries:** runs `solution < input.txt` and `brute < input.txt` via `subprocess.check_output`, capturing stdout. If either crashes or returns non-zero, the script reports a runtime error for that seed and stops.
    3) **Compare outputs:** tokenizes both outputs with `.split()` to ignore whitespace differences; if unequal, prints the failing seed, the contents of `input.txt`, the brute output (expected), and the solution output (found), then stops.
    4) **Progress logs:** every 10 successful tests, prints a single-line status with carriage return to avoid flooding the console.
  - After the loop ends (by mismatch, runtime error, or hitting `MAX_TESTS`), prints a completion message.

## How to run
```bash
python tester.py
```

## Reproducing a specific case manually
```bash
gen 123 > input.txt
solution < input.txt
brute < input.txt
```
- Use this when the automated loop reports a failing seed; rerun with that seed to debug locally or under a debugger.

## Behavioral details and gotchas
- **Whitespace-agnostic compare:** `.split()` comparison prevents false negatives from extra spaces or newlines.
- **Overwrite warning:** `input.txt` is overwritten on every iteration; if you need to preserve a failing case, copy it before rerunning.
- **Runtime errors:** `subprocess.check_output` will raise if the program exits non-zero; the script reports and stops immediately so you see the first failure.
- **Compiler/tooling assumptions:** expects `g++` and Python 3 on PATH. Adjust commands if you use clang or need custom flags.
- **Throughput vs. visibility:** progress prints every 10 tests; tune this if you want more or less chatter.
