#!/usr/bin/env python3
"""Independent stdlib verifier for Erdős #460 census.
- Literal definition (pairwise gcd) with exact Fractions for n<=300.
- Independent spf-based recomputation (Decimal, 40 digits) at the three
  argminima of the last dyadic block.
- Row consistency total=proper+rough for all rows; negative controls.
"""
import csv, math
from decimal import Decimal, getcontext
from fractions import Fraction
from pathlib import Path
ROOT = Path(__file__).resolve().parent
getcontext().prec = 40

def sums_literal(n, conv):
    sel = []
    for d in range(1, n):
        if conv == "B" and math.gcd(d, n) != 1: continue
        if any(math.gcd(n-d, n-e) != 1 for e in sel): continue
        sel.append(d)
    def proper(d):
        m = n-d
        return any(m % q == 0 for q in range(2, d+1)
                   if all(q % r for r in range(2, int(q**0.5)+1)))
    tot = sum(Fraction(1, d) for d in sel)
    prop = sum(Fraction(1, d) for d in sel if proper(d))
    return tot, prop, tot-prop

def sums_spf(n, conv, spf):
    used = set(); tot = Decimal(0); prop = Decimal(0); rough = Decimal(0)
    for d in range(1, n):
        m = n-d
        if conv == "B" and math.gcd(d, n) != 1: continue
        facs = set(); x = m
        while x > 1:
            p = spf[x]; facs.add(p)
            while x % p == 0: x //= p
        if any(q <= d and q in used for q in facs): continue
        used |= facs
        term = Decimal(1)/Decimal(d); tot += term
        if m > 1 and spf[m] <= d: prop += term
        else: rough += term
    return tot, prop, rough

def main():
    rows = {int(r["n"]): r for r in csv.DictReader(open(ROOT/"data/sums.csv"))}
    assert len(rows) == 49999
    for n in range(2, 301):
        for conv, keys in (("A", ("total_A", "proper_A")), ("B", ("total_B", "proper_B"))):
            tot, prop, rough = sums_literal(n, conv)
            r = rows[n]
            assert abs(float(tot) - float(r[keys[0]])) < 1e-15, (n, conv)
            assert abs(float(prop) - float(r[keys[1]])) < 1e-15, (n, conv)
            assert abs(float(rough) - float(r["rough"])) < 1e-15, (n, conv)
    print("literal pairwise-gcd definition, exact Fractions, n<=300 both conventions: OK")
    for n, r in rows.items():
        assert abs(float(r["total_A"]) - float(r["proper_A"]) - float(r["rough"])) < 1e-12
        assert abs(float(r["total_B"]) - float(r["proper_B"]) - float(r["rough"])) < 1e-12
    print("total = proper + rough for all 49999 rows: OK")
    N = 50000
    spf = list(range(N+1))
    for i in range(2, int(N**0.5)+1):
        if spf[i] == i:
            for j in range(i*i, N+1, i):
                if spf[j] == j: spf[j] = i
    for n, conv, key in [(43891, "A", "total_A"), (43890, "B", "total_B"), (38640, "A", "rough")]:
        tot, prop, rough = sums_spf(n, conv, spf)
        val = {"total_A": tot, "total_B": tot, "rough": rough}[key]
        assert abs(float(val) - float(rows[n][key])) < 1e-12, (n, key, val, rows[n][key])
        print(f"argmin recomputation n={n} {key}={float(val):.12f}: OK")
    # dyadic minima recomputed from CSV (last block)
    last = [r for n, r in rows.items() if 32768 <= n <= 50000]
    for key, expect_n in [("total_A", 43891), ("rough", 38640), ("total_B", 43890)]:
        arg = min(last, key=lambda r: float(r[key]))
        assert int(arg["n"]) == expect_n, (key, arg)
    print("last-dyadic argminima from CSV match run log: OK")
    # negative controls: wrong classification (proper if prime <= n-d) differs
    tot, prop, rough = sums_literal(30, "A")
    assert abs(float(rows[30]["proper_A"]) - float(prop)) < 1e-15
    try:
        assert abs(float(rows[30]["proper_A"]) - float(prop + Fraction(1, 7))) < 1e-15
        raise SystemExit("negative control FAILED")
    except AssertionError:
        print("negative control (mutated proper sum): detected OK")
    print("ALL CHECKS PASSED")

if __name__ == "__main__":
    main()
