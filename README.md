# Erdős #1191 ($1000) — quadratic Golomb profile: upper bounds for ρ₄₁…ρ₅₀

**Outcome: finite PARTIAL result only.** For Golomb rulers
0=b₀<b₁<…<bₙ (all pairwise differences distinct) let
ρₙ = min max_{1≤k≤n} b_k/k². Explicit witnesses (`witnesses.txt`,
n=44, 46, 47, 50; smaller indices by prefixes) give

| n | ρₙ ≤ | decimal |
|---|---|---|
| 41–44 | 1031/648 | 1.591049 |
| 45–46 | 1551/961 | 1.613944 |
| 47 | 2709/1600 | 1.693125 |
| 48–50 | 630/361 | 1.745152 |

(`bounds.csv`.) By monotonicity and DerFredy's exact ρ₂₉=495/392
(EPAD esybn7, VERIFIED), every ρₙ above also satisfies ρₙ ≥ 495/392
≈1.262755. Exact values for n≥30 are **not** determined; neither
asymptotic question of Erdős #1191 is resolved and this is **not a
prize claim**, although #1191 carries Erdős's $1000 prize.

Author: David Balsa <davidbp87@gmail.com>. Consent: yes, David
authorised the work, publication and submission. Produced with AI
assistance: Muse (Meta), model Muse Spark 1.3, with adversarial
self-review. David has not personally checked the mathematics.
No peer review.

## Prior work and novelty (checked 2026-12-28, before computing and again before publishing)
- DerFredy, EPAD httr89/esybn7 VERIFIED: exact ρ₂₂…ρ₂₉. No ρ₄₁…ρ₅₀
  value or bound was located in EPAD #1191 submissions (Dec-2026 items
  found are the k²·log₂(2k) envelope profile, a different quantity,
  and Lean formalisations of known asymptotic bounds).
- Author's own #1191 work: envelope Λ_n(1)=1/ln2 for n≤721,
  ρ₃₀≤13/10 and ρ₃₁…ρ₄₀ upper bounds (2026-12-27, repo
  davidbp87-droid/erdos-1191-rho31-40). This package extends the
  quadratic profile beyond n=40; it does not repeat those indices.
- OEIS A003022 (optimal Golomb lengths; terms and b-file to 28 marks,
  Links read 2026-12-28: no ρ profile), A005282 (greedy Sidon).
  Zenodo/DataCite Dec-2026 #1191 items located are asymptotic
  (Voskresenskii, Zenodo 25465347) or Lean kernels (25703725);
  teorth/erdosproblems issue search located no ρ₄₁+ table.
  Dated negative search, not a priority proof.

## Method and honest limits
Randomized DFS with restarts (`prdfs2.c`, nice -n 10; caps ⌊Vk²⌋,
first `keep` marks fixed from `prefix.txt`; parameters, node counts
and failed attempts in `search.log`). Heuristic failures below the
tabulated bounds are **not exclusions**; no lower bound beyond
495/392 is claimed.

## Verification (adversarial, second implementation, negative controls)
- `verify.py` (stdlib, exact Fractions): every witness Golomb (all
  pairwise differences distinct), prefix max ratios exactly
  `bounds.csv`, negative controls (perturbed mark, bound lowered by
  10⁻⁶) rejected.
- `alt_verify.py` (second implementation): Sidon pair sums distinct
  plus integer inequalities q·b_k≤p·k² tight somewhere, per bound.
- Clean-copy `./run.sh` PASS (see clean_test.log). SHA256SUMS included.

Repository: https://github.com/davidbp87-droid/erdos-1191-rho41-50
