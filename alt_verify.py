#!/usr/bin/env python3
"""Second implementation: Sidon pair sums distinct (equivalent to Golomb)
plus integer inequalities q*b_k <= p*k^2 for each tabulated bound p/q,
tight somewhere in 1..n."""
import csv, sys
from fractions import Fraction

def main():
    w={}
    for line in open("witnesses.txt"):
        t=[int(x) for x in line.split()]
        if t: w[t[0]]=t[1:]
    for wn,b in sorted(w.items()):
        sums=[b[i]+b[j] for i in range(wn+1) for j in range(i,wn+1)]
        assert len(set(sums))==len(sums), (wn,"Sidon pair sum repeated")
        print(f"witness n={wn}: {len(sums)} pair sums distinct")
    for row in csv.DictReader(open("bounds.csv")):
        n=int(row["n"]); f=Fraction(row["upper_bound_fraction"]); b=w[int(row["witness_n"])]
        tight=False
        for k in range(1,n+1):
            assert f.denominator*b[k] <= f.numerator*k*k, (n,k)
            if f.denominator*b[k]==f.numerator*k*k: tight=True
        assert tight, (n,"bound not tight on witness prefix")
    print("integer inequalities hold and are tight for n=41..50")
    print("PASS")
    return 0

if __name__=="__main__":
    sys.exit(main())
