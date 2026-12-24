#!/usr/bin/env python3
"""Independent verification for Erdős #478 factorial-residue census (stdlib).

Recomputes |A_p| directly (factorial residues as a Python set) for primes
p <= 2000 and compares with the CSV; recomputes summary statistics from the
full CSV; checks the socialist-prime condition |A_p| = p-2 occurs only at
p = 5 in range; negative control with a perturbed count.
"""
import csv, os

HERE = os.path.dirname(os.path.abspath(__file__))

def primes_upto(X):
    sieve = [True] * (X + 1); out = []
    for i in range(2, X + 1):
        if sieve[i]:
            out.append(i)
            if i * i <= X:
                for j in range(i * i, X + 1, i):
                    sieve[j] = False
    return out

def count_direct(p):
    seen = set(); f = 1
    for k in range(1, p):
        f = f * k % p; seen.add(f)
    return len(seen)

def main():
    rows = []
    with open(os.path.join(HERE, 'factorial_residue_counts.csv')) as fh:
        for line in fh:
            p, c = map(int, line.split()); rows.append((p, c))
    assert rows == sorted(rows) and len(set(p for p, _ in rows)) == len(rows)
    for p, c in rows:
        if p <= 2000:
            assert count_direct(p) == c, (p, c)
    socialist = [p for p, c in rows if p > 3 and c == p - 2]
    assert socialist == [5], socialist
    ratios = [(c / p, p, c) for p, c in rows]
    mean = sum(r for r, _, _ in ratios) / len(ratios)
    print(f'primes={len(rows)} max_p={rows[-1][0]} mean_ratio={mean:.12f}')
    print('min_ratio', min(ratios), 'max_ratio', max(ratios))
    gt = [t for t in ratios if t[1] > 200000]
    print('p>200000: min', min(gt), 'max', max(gt), 'count', len(gt))
    # OEIS A210184 overlap: a(n) = |A_{p_n}| + 1 (includes residue 0 from p!)
    # first 10 values from OEIS page: 2,3,4,5,6,10,12,12,17,19
    assert [c + 1 for _, c in rows[:10]] == [2, 3, 4, 5, 6, 10, 12, 12, 17, 19]
    # negative control
    p, c = rows[100]
    assert count_direct(p) != c + 1 or p > 2000
    bad = list(rows); bad[10] = (bad[10][0], bad[10][1] + 1)
    assert any(count_direct(p) != c for p, c in bad if p <= 2000)
    print('OK: direct recomputation to 2000, OEIS prefix, socialist check; negative control rejected')

if __name__ == '__main__':
    main()
