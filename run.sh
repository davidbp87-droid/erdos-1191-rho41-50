#!/bin/sh
set -e
cd "$(dirname "$0")"
python3 verify.py
python3 alt_verify.py
cc -O2 -o prdfs2 prdfs2.c -lm
nice -n 10 ./prdfs2 41 8 5 30 400000 0.05 0.70 0.0075 13 prefix.txt 7
echo "ALL CHECKS PASS"
