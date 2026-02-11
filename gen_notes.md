# gen.cpp helper notes

This file is a grab-bag of reusable random-data utilities. Main just wires these pieces together for the current task; the sections below document the helpers themselves so you can lift them into other generators. Intuition or flow inside main is intentionally omitted.

## Random engine setup
- `mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());`
	- 64-bit Mersenne Twister; good quality and fast for `long long` ranges.
	- Seeds off a steady clock so each run differs by default. For deterministic runs, pass a numeric seed as argv[1] and reseed: `rng.seed(atoi(argv[1]));`.
- Why `_64`? It allows `uniform_int_distribution<long long>` without truncation; safer when generating large values.

## Core helper functions
- `long long get_rand(long long l, long long r)`
	- Returns a uniform integer in `[l, r]` using `uniform_int_distribution<long long>`.
	- Asserts `l <= r` so bad ranges fail fast.

- `vector<int> gen_array(int n, int min_val, int max_val)`
	- Builds a length-`n` vector with independent samples in `[min_val, max_val]`.
	- Duplicates are allowed; use when uniqueness is not required.
	- Complexity: O(n) draws from the RNG.

- `vector<int> gen_permutation(int n)`
	- Produces a random permutation of `1..n`.
	- Implementation: fill with `iota`, then `shuffle` with `rng`.
	- Use this when you need all distinct values with equal probability.

- `string gen_string(int len, bool lowercase_only = true)`
	- Generates a random string of length `len`.
	- Character range: `a..z` if `lowercase_only`; `A..Z` otherwise.
	- Each character is an independent draw via `get_rand`.

## Practical reuse patterns
- Prefer routing every random choice through `get_rand` to keep a single abstraction point (makes it easier to change distributions or inject logging).
- To change value ranges, adjust the helper arguments instead of editing the RNG logic.
- For reproducibility while debugging, always pass an explicit seed to the generator; you can log it alongside failing tests.
- When you need structured data (trees, graphs), combine `gen_permutation` with deterministic constructions (e.g., attach edges in order, then permute labels) for uniformity.

## Quick example recipes (drop-in snippets)
- **Distinct shuffled values 1..n:** `auto p = gen_permutation(n);`
- **Random array in [L, R]:** `auto a = gen_array(n, L, R);`
- **Random lowercase string:** `auto s = gen_string(len);`
- **Random mixed-case string:** `auto s = gen_string(len, false);`
