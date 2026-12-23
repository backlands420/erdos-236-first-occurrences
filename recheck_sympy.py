#!/usr/bin/env python3
# Recompute f(n) = #{k >= 0 : n - 2^k is prime} with sympy.isprime for every listed n with f(n) >= 21.
from sympy import isprime
rows = [l.split() for l in open("values_f_ge_21_upto_1e11.txt") if l.startswith("HIT")]
bad = 0
for _, a, b in rows:
    n, f = int(a.split("=")[1]), int(b.split("=")[1])
    g = sum(1 for k in range(64) if (1 << k) < n and isprime(n - (1 << k)))
    bad += g != f
print(len(rows), "values rechecked, mismatches:", bad)
