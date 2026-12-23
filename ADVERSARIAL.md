# Adversarial self-review

Checked before publication, trying to refute the claim F(4) ≥ 399:

1. **Convention.** Erdős–Spencer define F(k) with P(S) ⊂ [n]: subset
   sums must lie in {1,…,N}, i.e. sum(A) ≤ N, A a set of distinct
   elements. Both checkers use exactly this. If a reader instead
   allowed sum(A) > N with colours extended somehow, that is a
   different function and no claim is made about it.
2. **Off-by-one.** A colouring of {1,…,398} with no monochromatic
   4-set shows the least forcing N exceeds 398, i.e. F(4) ≥ 399, not
   398. w397 alone would give F(4) ≥ 398.
3. **Indexing.** Character i of w398.txt is the colour of i (1-based);
   the file is one 398-character line plus newline, 205 ones.
   SHA-256 5c2b38762c9fb647647715a10d507aef50f164a779442531c2cece3c5bdd705f.
4. **Checker bugs.** Two algorithms written separately: direct
   quadruple enumeration (41,621,052 eligible sets, mono=0) and
   bitset growing (mono counts 398/9621/22998/0). They agree on the
   known w396 (40,781,268 eligible; 396/9503/22488/0) and on negative
   controls (all-zero length 40: 2724/2724 mono; w398+0: 12 mono;
   w398+1: 120 mono). The search program's own violation count is not
   used as evidence.
5. **Novelty.** Dated search 2026-12-23: erdosproblemaday #531 report
   and submission u2udx4 give F(4) ≥ 397 (Akbaba, Oct 2026) as the
   record, F(5) ≥ 1514; web search found nothing larger for F(4).
   This is search evidence, not a proof of absence; no absolute
   priority claim.
6. **Scope.** Finite lower bound only. F(4) exact value, upper bounds,
   growth of F(k) (the actual #531 question) and any prize: untouched
   / not claimed. N=399 was attempted, best 1 violation, not claimed.
7. **Credit / provenance.** Search started from Akbaba's w396 (CC0
   witness data, nakata-app/erdos-531-folkman); no upstream code was
   run or copied. All code here is original to this work.
8. **Disclosure.** AI-assisted (Muse Spark 1.3) under David Balsa's
   authorisation; David has not personally checked the mathematics;
   not human peer review. The witness stands or falls by the two
   checkers, not by trust in the search.
