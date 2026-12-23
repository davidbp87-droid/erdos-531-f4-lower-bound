# Erdős Problem #531: a lower bound for F(4)

## Problem

Let F(k) be the least N such that every 2-colouring of {1,…,N} contains a
k-element set A whose nonempty subset sums are all the same colour
(Erdős Problem #531, erdosproblems.com/531). A set A counts only when
sum(A) ≤ N, since colours are defined only on {1,…,N}; the elements of A
are distinct. Estimating the growth of F(k) is open: the best general
bounds are doubly exponential below (Balogh–Eberhard–Narayanan–
Treglown–Wagner 2017) and tower-type above (Taylor 1981). Exact values
F(1)=1, F(2)=9, F(3)=54 are known; for k=4 the best previously reported
explicit witness was a colouring of {1,…,396} with no monochromatic
4-set, i.e. F(4) ≥ 397 (Atakan Akbaba, October 2026,
github.com/nakata-app/erdos-531-folkman, verified by
erdosproblemaday.com, submission u2udx4).

## Result

`witnesses/w398.txt` is a 2-colouring of {1,…,398} (character i is the
colour of i) with no set {a<b<c<d}, a+b+c+d ≤ 398, whose 15 nonempty
subset sums are monochromatic. Hence

**F(4) ≥ 399.**

This is a finite lower-bound witness only. It does not determine F(4),
does not bound F(4) above, and says nothing about the growth of F(k) or
about any prize (none is attached to #531 as far as we know).

## Verification (two independent checkers)

```sh
cc -O2 -o verify_direct verify/verify_direct.c
./verify_direct witnesses/w398.txt
# expected: N=398 tested=41621052 mono=0

python3 verify/verify_grow.py 4 witnesses/w398.txt
# expected: mono_counts[1..4]=[398, 9621, 22998, 0]
```

`verify_direct.c` enumerates every eligible quadruple directly.
`verify_grow.py` grows monochromatic sets with bitsets, a different
algorithm. Negative controls: an all-zero colouring of {1,…,40} gives
tested=2724 mono=2724 (exit 1); the previously known w396 witness
reproduces tested=40781268 mono=0 and mono counts 396/9503/22488/0.

## How it was found

Exact-gain min-conflicts local search with tabu and iterated
perturbation by "safe" flips (positions whose flip creates at most 3
new monochromatic 4-sets), starting from Akbaba's w396 colouring
extended by one position (w397, also included), then extended again to 398. The gain of every flip is computed exactly
in one enumeration of monochromatic and 1-defect subset-sum sets
(`search/repair_gain.c`). Search logs are in `logs/`.

## Authorship and AI disclosure

David Balsa <davidbp87@gmail.com>. The search, code and text were
produced with substantial AI assistance (Muse Spark 1.3, including
adversarial-review subagents) under David's authorisation to publish;
David has not personally checked the mathematics. This is not human
peer review. The witness itself is checkable by the two programs above
without trusting the search.
