# Submission — Erdős #1191 finite partial (ρ₄₁…ρ₅₀ upper bounds)

Claim type: PARTIAL — finite upper bounds, problem remains open,
no prize claim.

For Golomb rulers 0=b₀<…<bₙ let ρₙ=min max_{1≤k≤n} b_k/k².
Explicit witnesses give ρ₄₁…ρ₄₄ ≤ 1031/648, ρ₄₅,ρ₄₆ ≤ 1551/961,
ρ₄₇ ≤ 2709/1600, ρ₄₈…ρ₅₀ ≤ 630/361, extending the author's
ρ₃₁…ρ₄₀ bounds (2026-12-27) and DerFredy's exact ρ₂₉=495/392
(lower bound by monotonicity). Exact values for n≥30 undetermined.

Code, witnesses, search log and verifiers:
https://github.com/davidbp87-droid/erdos-1191-rho41-50
Reproduce: ./run.sh (verify.py + alt_verify.py + DFS smoke test).

Signed: David Balsa <davidbp87@gmail.com>. Publication consent: yes.
AI disclosure: Muse (Meta) Spark 1.3. David authorised the work and
did not personally check the mathematics. No peer review.
