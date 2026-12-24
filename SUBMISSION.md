Subject: Erdős Problem #478 — PARTIAL — exact census of |A_p| for primes p <= 300,000

Dear Erdős Problem a Day team,

I submit a finite partial result on Erdős Problem #478. The problem
remains open; this is not a complete solution and claims no prize.

Result: exact |A_p| = |{k! mod p : 1<=k<p}| for all 25,997 primes
p<=300,000, extending the OEIS A210184 b-file (p<=104,729) and the
Botnet census to 200,000 (whose extremes we reproduce exactly).
Mean ratio 0.632095138447; in 200,000<p<=300,000 min ratio
0.629079698410 at p=211,811, max ratio 0.635309034082 at p=237,401,
largest deviation from 1-1/e is 0.003188475253. Only socialist prime
in range is p=5.

Package (code, data, logs, verification): https://github.com/davidbp87-droid/erdos-478-factorial-residues-census

Method and verification are documented in the package README, including
an independent second implementation (Wilson pairing) agreeing byte-for-byte
to p<=100,000 and a negative control. Caveats: finite census only;
socialist-prime range far inside the published 10^11 search.

Outcome class: PARTIAL (finite census).
Consent to publish this submission and the package: yes.

Disclosure: this work was prepared with AI assistance (Muse, Meta,
Spark 1.3) at my direction. I authorised the work and this submission
but did not personally check the mathematics. It has not been peer
reviewed.

David Balsa <davidbp87@gmail.com>
