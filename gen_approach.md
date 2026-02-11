# Approach for `gen.cpp`

## Goal
Produce simple randomized test data for problems expecting three integers `n x y` with `1 ≤ y < x`, followed by an integer array.

## Randomness setup
- Use a global `mt19937_64` engine seeded from `steady_clock`. Optional CLI argument reseeds for reproducibility (`./gen <seed>`).
- Helper `get_rand(l, r)` wraps `uniform_int_distribution` with an assert guard on bounds.

## Helper building blocks
- `gen_array(n, min_val, max_val)`: length-`n` vector with independently sampled values in `[min_val, max_val]` (duplicates allowed).
- `gen_permutation(n)`: builds `1..n` with `iota`, then `shuffle` for a random permutation (all values distinct).
- `gen_string(len, lowercase_only)`: draws `len` random letters in the chosen case range; available if string data is needed.

## Main generation flow
1) Seed: if a seed argument exists, call `rng.seed(atoi(argv[1]))`; else keep the time-based seed.
2) Parameters:
   - `n` in `[1, 10]`.
   - `x` in `[2, 20]`.
   - `y` in `[1, x-1]` (sampled after `x`, so always valid without retries).
3) Print `n x y` on one line.
4) Array:
   - Default path uses `gen_array(n, 1, 100)` (duplicates allowed).
   - Alternative (commented) uses `gen_permutation(n)` for distinct values.
5) Print the array space-separated on its own line.

## How to adapt quickly
- Change ranges by editing the `get_rand` arguments for `n, x, y` and the array generator.
- Switch to distinct elements by uncommenting the `gen_permutation` line and commenting out `gen_array`.
- Use `gen_string` when string test data is required; choose casing via `lowercase_only`.
- For reproducible tests, always pass a fixed seed; omit it to get fresh randomness each run.
