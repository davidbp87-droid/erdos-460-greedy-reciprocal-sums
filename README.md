# Erdős #460 — truncated greedy reciprocal sums, both conventions, n<=50,000

## Problem and status
Scan d=1,2,...; select d if n-d is coprime to all previously selected n-e.
Convention B (erdosproblems.com) includes e=0, i.e. gcd(d,n)=1; convention A
(Erdos-Graham) omits it. Does sum_{0<d<n, selected} 1/d tend to infinity?
What about the proper subsum (some prime q<=d divides n-d) and its rough
complement? Without truncation d<n the sum diverges trivially (terms n+p).
Dec 2026: proper-only non-divergence was registered with a Lean proof
(Palomar, 24 Dec 2026) and a distributional claim (DotCSV, 18 Dec 2026);
divergence of the total and of the rough subsum remains open.

## Finite result obtained here
Exact census (long-double sums, see caveats) for n=2..50,000, both
conventions, total/proper/rough (data/sums.csv). Last dyadic block
[32,768,50,000]:
- total_B min 2.111411433207 at n=43,890, mean 2.850877898035.
- total_A min 2.593750456895 at n=43,891, mean 3.168301117054.
- rough   min 1.825899811780 at n=38,640, mean 2.519750201651.
Dyadic minima of total_B grow slowly (1.961 at [1024,2048) to 2.111 in the
last block); rough minima grow from 1.669 to 1.826 over the same range.
Full dyadic table in logs/run.log.

## Method
Selection test via distinct prime factors: only prime factors q<=d of n-d
can conflict with earlier selections (q>d would divide d-e<d<q). Distinct
prime factors precomputed by spf sieve; used-prime timestamps per (n,conv).

## Caveats
Sums are long double; literal pairwise-gcd definition with exact Fractions
agrees for n<=300, and last-block argminima were recomputed independently
(Decimal). Proper-sum non-divergence is not claimed here (already claimed
elsewhere Dec 2026); this census concerns total/rough minima. No OEIS
sequence for these sums was identified in a bounded search.
This is a partial finite advance only: the problem remains open, no complete
solution and no prize eligibility is claimed.

## Files
main.c, verify.py, data/sums.csv, logs/run.log, logs/verify.log, README.md, ADVERSARIAL.md, SUBMISSION.md, SHA256SUMS.

## Reproduction
```
gcc -O2 -std=c11 -o main main.c -lm && nice -n 10 ./main 50000 data/sums.csv && python3 verify.py
```
CPU was run with `nice -n 10`. verify.py uses only the Python standard library.
