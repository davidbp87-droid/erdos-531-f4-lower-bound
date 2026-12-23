#!/usr/bin/env python3
"""Independent bitset-grower verifier for Erdos #531 witnesses (any k).
Counts monochromatic FS(A) sets by size |A|=1..k.
Usage: verify_grow.py k witness.txt
"""
import sys
k = int(sys.argv[1])
s = [int(ch) for ch in open(sys.argv[2]).read() if ch in '01']
N = len(s)
bits = [0, 0]
for x in range(1, N + 1):
    bits[s[x - 1]] |= 1 << x
counts = [0] * (k + 1)
def rec(kk, sum_, c, last, sums):
    cand = bits[c]
    for t in sums:
        cand &= bits[c] >> t
    lo, hi = last + 1, min(N, N - sum_)
    if lo > hi:
        return
    cand &= ((1 << (hi + 1)) - 1) ^ ((1 << lo) - 1)
    while cand:
        lsb = cand & -cand
        x = lsb.bit_length() - 1
        cand -= lsb
        counts[kk + 1] += 1
        if kk + 1 < k:
            rec(kk + 1, sum_ + x, c, x, sums + [x] + [x + t for t in sums])
for c in range(2):
    rec(0, 0, c, 0, [])
print(f"N={N} k={k} mono_counts[1..{k}]={counts[1:]}")
sys.exit(1 if counts[k] else 0)
