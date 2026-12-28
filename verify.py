#!/usr/bin/env python3
"""Exact verifier: witnesses are Golomb rulers; prefix max ratios = bounds.csv.
Negative controls must be rejected."""
from fractions import Fraction
import csv, sys

def load_witnesses(path="witnesses.txt"):
    w={}
    for line in open(path):
        t=[int(x) for x in line.split()]
        if t: w[t[0]]=t[1:]
    return w

def check(w, rows):
    for n,frac,wn in rows:
        b=w[wn]
        assert len(b)==wn+1 and b[0]==0, (n,"length/start")
        assert all(b[i]<b[i+1] for i in range(wn)), (n,"increasing")
        diffs=[b[j]-b[i] for j in range(wn+1) for i in range(j)]
        assert len(set(diffs))==len(diffs), (n,"Golomb: repeated difference")
        r=max(Fraction(b[k],k*k) for k in range(1,n+1))
        assert r==frac, (n,"prefix max ratio",r,frac)
    return True

def main():
    w=load_witnesses()
    rows=[]
    for row in csv.DictReader(open("bounds.csv")):
        rows.append((int(row["n"]),Fraction(row["upper_bound_fraction"]),int(row["witness_n"])))
    assert [r[0] for r in rows]==list(range(41,51))
    check(w,rows)
    print("witnesses Golomb, prefix max ratios match bounds.csv for n=41..50")
    # negative controls
    bad=dict(w); b=list(w[44]); b[20]+=1; bad[44]=b
    try:
        check(bad,rows); print("FAIL negative control 1 accepted"); return 1
    except AssertionError:
        print("negative control 1 (perturbed mark) rejected")
    badrows=[(n,f-Fraction(1,10**6),wn) for n,f,wn in rows]
    try:
        check(w,badrows); print("FAIL negative control 2 accepted"); return 1
    except AssertionError:
        print("negative control 2 (bound lowered by 1e-6) rejected")
    print("PASS")
    return 0

if __name__=="__main__":
    sys.exit(main())
