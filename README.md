# Erdős Problem #478 — exact census of |A_p| for primes p ≤ 300,000

## Problem

Erdős Problem #478 (https://www.erdosproblems.com/478). For a prime p let
A_p = {k! mod p : 1 ≤ k < p}. Is |A_p| ~ (1 − 1/e)p as p → ∞ through
primes? The problem is open; the best lower bound in the sources checked
is |A_p| ≫ p^{8/15} (Hu, July 2026, improving (√2−o(1))p^{1/2}).
It is also open whether infinitely many "socialist primes" exist
(|A_p| = p−2); the only known one is p = 5, and none exist with
5 < p < 10^11 (Andrejić–Tatarevic 2016). No prize is attached in the
sources checked.

This package is a **finite partial result**: exact values of |A_p| for
every prime p ≤ 300,000. It does not solve the problem.

## Result (exact, 24 Dec 2026)

`factorial_residue_counts.csv` lists (p, |A_p|) for all 25,997 primes
p ≤ 300,000 (largest p = 299,993, |A_p| = 189,802). This extends the
OEIS A210184 b-file (10,000 terms, p ≤ 104,729; note OEIS a(n) =
|A_{p_n}| + 1, including the residue 0 from p!) and the Botnet census
to p ≤ 200,000 (Sep 2026), whose published extremes in
105,001 ≤ p ≤ 200,000 we reproduce exactly (min ratio 67,670/107,741,
max ratio 107,339/168,937).

Summary (1 − 1/e = 0.632120558829…):

| range | #primes | mean |A_p|/p | min ratio (at p) | max ratio (at p) |
|---|---|---|---|---|
| p ≤ 300,000 | 25,997 | 0.632095138447 | 0.454545 (11) | 0.695652 (23) |
| 104,729 < p ≤ 300,000 | 15,997 | 0.632110436289 | 0.628080 (107,741) | 0.635379 (168,937) |
| 200,000 < p ≤ 300,000 | 8,013 | 0.632116864164 | 0.629080 (211,811) | 0.635309 (237,401) |

In the new range 200,000 < p ≤ 300,000 the largest deviation from
1 − 1/e is 0.003188475253 (at p = 237,401). The only socialist prime
in range is p = 5, as expected from the much larger published search.

## Method

`census478.c`: sieve of Eratosthenes to 300,000; for each prime p,
iterate f ← f·k mod p for k = 1,…,p−1 with a timestamped seen-array,
counting first hits; Wilson's theorem (p−1)! ≡ −1 is asserted for
every odd prime. Exact integer arithmetic. (The run was originally
aimed at 500,000 and was truncated at the completed 300,000 boundary
under shared-CPU load; all rows p ≤ 300,000 are complete.)

## Verification

- `verify478.py` (stdlib): direct recomputation for p ≤ 2,000, OEIS
  A210184 prefix, socialist check, summary statistics recomputed from
  the CSV, negative control. See `verify.log`.
- `verify478b.c`: independent second implementation using Wilson
  pairing (p−j)! ≡ (−1)^j/(j−1)! with batch inversion; its output for
  p ≤ 100,000 is byte-identical to the census prefix (9,592 rows).
- Published Botnet extremes to 200,000 reproduced exactly (above).

## Novelty check (24 Dec 2026)

Searched erdosproblems.com #478, OEIS A210184 (b-file 10,000 terms per
Botnet reproduction, Sep 2026), Zenodo/web for December 2026 censuses.
No census beyond p = 200,000 was found. Search result, not a proof of
priority.

## Caveats

- Finite census only; the asymptotic and socialist-prime questions
  remain open, and the socialist range here is far inside the
  published 10^11 search.

## Reproduce

```
gcc -O2 -o census478 census478.c -lm
./census478 300000 factorial_residue_counts.csv
python3 verify478.py
gcc -O2 -o verify478b verify478b.c && ./verify478b 100000 | diff - <(head -9592 factorial_residue_counts.csv)
```

## Disclosure

Prepared with AI assistance (Muse, Meta, Spark 1.3) at the direction of
David Balsa, who authorised the work and the submission but did not
personally check the mathematics. No peer review.
