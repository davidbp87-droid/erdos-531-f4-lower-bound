# Search log (2026-12-23, all runs `nice -n 10`, shared CPU)

Pilot results at N=397 starting from Akbaba's w396 (append 0: 35
monochromatic 4-sets; append 1: 140):

- Random-start annealing, 60 s: violations 3009 → 963. Useless.
- CEGAR + MILP (HiGHS) minimising Hamming distance: stalled, distance
  5 after 10 rounds / 100 s, still thousands of violations.
- CEGAR + MILP with all 37,325 one-defect clauses: first MILP hit its
  160 s limit at distance 25 with 1,188 violations.
- Exact-gain min-conflicts + tabu (gain of every flip computed exactly
  from monochromatic + 1-defect sets): best 11 violations.
- Adding iterated perturbation by 1–6 "safe" flips (flip creates ≤3
  new monochromatic 4-sets) from the incumbent: best 2 (seed 21,
  60 s), then 1 (seed 73, append-1 start, 100 s), then 0 at step 77 of
  restart 5 (seed 74 from the 1-violation incumbent, ~15 s). That is
  `witnesses/w397.txt`, SHA-256
  f9ace23a316ddf2ea55819d921b71485981fcc3cd780dbe6f81342a02518b47c.

Extension to N=398 from w397 (seed 81): 0 violations at restart 7,
~22 s. That is `witnesses/w398.txt`, SHA-256
5c2b38762c9fb647647715a10d507aef50f164a779442531c2cece3c5bdd705f,
205 ones, mono counts 398/9621/22998/0, 41,621,052 eligible sets.

Extension to N=399 was attempted and stopped (stop condition: six
100 s chunks): best 1 violation (seed 93 from w398+0, which itself has
12; w398+1 has 120). No w399 witness is claimed.

Reproduce the search (stochastic; timings vary):

```sh
cc -O2 -o repair_gain search/repair_gain.c
./repair_gain 397 100 73 w396p1.txt best397.txt   # needs Akbaba w396 + '1'
./repair_gain 398 100 81 witnesses/w397.txt best398.txt
```
