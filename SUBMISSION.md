# Submission — Erdős Problem #531 (partial, finite lower bound)

**Claim.** F(4) ≥ 399, where F(k) is the least N such that every
2-colouring of {1,…,N} contains a k-element set A of distinct positive
integers with sum(A) ≤ N whose nonempty subset sums are all one colour.

**Witness.** `witnesses/w398.txt` in the repository below: a colouring
of {1,…,398} with no monochromatic 4-set. SHA-256: 5c2b38762c9fb647647715a10d507aef50f164a779442531c2cece3c5bdd705f.

**Repository.** https://github.com/davidbp87-droid/erdos-531-f4-lower-bound
(commit 0b0807fd38513809aa0e36e3aeaae22b4ee02342)

**How to check (two independent programs, no trust in the search).**

```sh
cc -O2 -o verify_direct verify/verify_direct.c
./verify_direct witnesses/w398.txt        # N=398 tested=41621052 mono=0
python3 verify/verify_grow.py 4 witnesses/w398.txt   # mono_counts[...,0]
```

Negative control: all-zero colouring of {1,…,40} gives mono=2724.
The checkers also reproduce the previous record witness w396
(tested=40781268, mono=0; mono counts 396/9503/22488/0).

**Context / novelty.** Best previously found by us: F(4) ≥ 397
(Akbaba, Oct 2026, verified submission u2udx4); F(3)=54 exact;
general bounds doubly exponential below / tower above. A dated search
on 2026-12-23 (erdosproblemaday #531 pages, web search for F(4) values
≥397) found no larger witness; this is search evidence, not a proof of
absence, and no absolute priority claim is made.

**Scope.** Finite lower bound only. F(4) exact value, upper bounds and
the growth of F(k) — the actual question of #531 — remain open. No
prize is claimed.

**Method.** Exact-gain min-conflicts + tabu + iterated safe-flip
perturbation starting from Akbaba's w396 (CC0), code and logs in repo.

**Disclosure.** David Balsa <davidbp87@gmail.com>. Produced with
substantial AI assistance (Muse Spark 1.3, adversarial-review
subagents) under David's authorisation; David has not personally
checked the mathematics; not human peer reviewed.
