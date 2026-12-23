# Erdős Problem #236: f(n) = #{k ≥ 0 : n − 2^k prime} for all n ≤ 10^11

Erdős #236 asks whether f(n) = o(log n). This is finite data, not progress on the asymptotic question.

**Results (n ≤ 10^11, exhaustive):**

- The least n with f(n) = 21 is **20,120,840,025**, and the least n with f(n) = 22 is **14,333,278,245**.
  These extend OEIS A109926, which stops at a(20) = 2,282,745,465.
- max_{n ≤ 10^11} f(n) = **22**, attained by exactly 9 values of n:
  14333278245, 18979130775, 22382606805, 38473323945, 43059322785, 75667163325, 91312608855, 92650677405, 93786175215.
- Counts of odd n ≤ 10^11 with f(n) = m: m=18: 11051, 19: 2101, 20: 334, 21: 53, 22: 9.
  erdosproblemaday.com's July report had max f = 19 for n ≤ 10^9, with four maximizers; our program reproduces that (4 values with f = 19 up to 10^9).
- Not a global record: rolottr/erdos-236-prime-plus-power-of-two (submission qus7j9, Dec 2026) certifies f(397765703540370165) = 26
  for a single much larger n. Our claim is only the exhaustive range n ≤ 10^11.

Even n have f(n) ≤ 2, so only odd n matter. For odd n > 3 the term k = 0 never counts, because n − 1 is even and > 2.

**Method.** `f236.c` builds a bitset of the odd primes up to 10^11 with a segmented sieve (6.25 GB), then
adds the 36 shifted copies (shift 2^(k−1) in odd-index space) into bit-sliced counters, 64 values of n per word.
It takes 5 minutes on one core.

**Checks.**

- `g236_independent.c` is a second program with a different sieve and a direct loop over k for every odd n.
  Run to 2.1·10^10, it gives the same first occurrences for m = 19, 20, 21, 22.
- Both programs reproduce OEIS A109926 a(12)…a(20).
- `recheck_sympy.py` recomputes f(n) with sympy's isprime for all 62 values with f ≥ 21: 0 mismatches.
- `w236.c`, written separately by a second Claude session, redoes the whole range to 10^11 with a different layout
  (blocks of n, one segmented sieve window per block for the small shifts and one per large shift, bit-sliced counters,
  about 12 minutes on two cores, `./w236 100000000000 0 2` and `./w236 100000000000 1 2`). It gives the same 62 values
  with f ≥ 21, the same counts for m = 12…22, the same first occurrences, and no n with f ≥ 23 (`log_w236_1e11.txt`).
  `recheck_mr.py` recomputes those 62 values with a deterministic Miller–Rabin test (no sympy): 0 mismatches
  (`log_recheck_mr.txt`).

Reproduce: `gcc -O3 -march=native -o f236 f236.c -lm && ./f236 100000000000` (about 6.5 GB of RAM).

Tools: Claude Opus 5.6 (Anthropic) wrote and ran the programs; a separate Claude session wrote and ran `w236.c` and `recheck_mr.py`. No priority claim beyond OEIS A109926 and erdosproblemaday.com's /report/236.
