# Erdős Problem #1109 — New Squarefree-Sumset Lower Bounds for $N = 10^4, 3\cdot 10^4, 10^5$ and Explicit $a(k)$ Table ($101 \le k \le 255$)

This repository provides self-contained, independently dual-verified explicit sets advancing the finite computational frontier of **Erdős Problem #1109** ([erdosproblems.com/1109](https://www.erdosproblems.com/1109), [erdosproblemaday.com/problem/1109](https://erdosproblemaday.com/problem/1109), OEIS [A392164](https://oeis.org/A392164) / [A392165](https://oeis.org/A392165)).

> **Scope note.** Erdős Problem #1109 asks for the asymptotic growth of $f(N)$ (whether $f(N) \le N^{o(1)}$ or $(\log N)^{O(1)}$), which remains **open**. All results here are explicit finite lower bounds on $f(N)$ (equivalently finite upper bounds on $a(k) = \min\{N : f(N) \ge k\}$); nothing here resolves the asymptotic conjecture.

## Problem Definition

Let $f(N)$ denote the maximum cardinality of a subset $A \subseteq \{1, 2, \dots, N\}$ such that every pairwise sum $a + b$ ($a, b \in A$, **including** diagonal sums $a + a = 2a$) is squarefree. Let $a(k) = \min\{N : f(N) \ge k\}$ (OEIS `A392165`). Note that any valid $A$ with $|A| \ge 2$ necessarily consists of odd squarefree integers lying in a single congruence class modulo $4$ ($1 \bmod 4$ or $3 \bmod 4$).

## Summary of Results

Prior verified finite bounds (December 2026):
- Exact values: OEIS `A392165` up to $a(66) = 3065$ (Leandre Jack, Kevin Russell; Erdős Frontier Atlas).
- $k = 67, 68$: $a(67) \le 3173$ (Nicolás Iglesias Garcia, `a9nfdd`, improving `2wvfme` and `syz433`), $a(68) \le 3311$ (David Balsa, `tiw6gy`).
- $k = 69, \dots, 100$: explicit upper bounds $a(k) \le M(k)$ with $M(80) = 4271$ and $M(100) = 7367$ (Bitmatico, `htpmhe`, [Zenodo 25579424](https://doi.org/10.5281/zenodo.25579424)).
- $k = 101, \dots, 108$: explicit upper bounds $a(101) \le 7619$, $a(102) \le 7643$, $a(103) \le 7895$, $a(104) \le 7919$, $a(105) \le 8219$, $a(106) \le 8495$, $a(107) \le 8819$, $a(108) \le 9095$ (Aleznox, [erdosproblemaday.com/submission/5345l4](https://erdosproblemaday.com/submission/5345l4), 25 Dec 2026, `Aleznox/erdos-1109`).
- Large-$N$ benchmark records: Yi Yu ([Zenodo 25014738](https://doi.org/10.5281/zenodo.25014738), 9 Dec 2026) proved $f(10^4) \ge 110$ (with maximum element $9921$), $f(3\cdot 10^4) \ge 156$, and $f(10^5) \ge 234$.

Our <!-- const:witness_count -->11<!-- /const --> Pareto-optimal explicit witness sets (`data/witnesses.json`) beat **all three** large-$N$ benchmarks from Yi Yu's 9 December note and provide verified explicit upper bounds $a(k) \le M(k)$ from our sets across all <!-- const:table_count -->155<!-- /const --> consecutive sizes $k \in \{$ <!-- const:table_min_k -->101<!-- /const -->$, \dots, $ <!-- const:table_max_k -->255<!-- /const -->$\}$:

| Benchmark scale $N$ | Prior bound (Yi Yu) | New verified bound | Gain | Witness $\max(A)$ | Tightened $a(k_{\text{prior}})$ |
|---:|---:|---:|---:|---:|---:|
| $10{,}000$ | $f(10^4) \ge$ <!-- const:prior_f_10k -->110<!-- /const --> | **$f(10^4) \ge$ <!-- const:new_f_10k -->115<!-- /const -->** | $+<!-- const:gain_10k -->5<!-- /const -->$ | <!-- const:max_elem_10k -->9867<!-- /const --> | $a(110) \le$ <!-- const:new_a_110 -->9223<!-- /const --> (was <!-- const:prior_a_110 -->9921<!-- /const -->, $-<!-- const:gain_a_110 -->698<!-- /const -->$) |
| $30{,}000$ | $f(3\cdot 10^4) \ge$ <!-- const:prior_f_30k -->156<!-- /const --> | **$f(3\cdot 10^4) \ge$ <!-- const:new_f_30k -->169<!-- /const -->** | $+<!-- const:gain_30k -->13<!-- /const -->$ | <!-- const:max_elem_30k -->29467<!-- /const --> | $a(156) \le$ <!-- const:new_a_156 -->24359<!-- /const --> |
| $100{,}000$ | $f(10^5) \ge$ <!-- const:prior_f_100k -->234<!-- /const --> | **$f(10^5) \ge$ <!-- const:new_f_100k -->255<!-- /const -->** | $+<!-- const:gain_100k -->21<!-- /const -->$ | <!-- const:max_elem_100k -->99545<!-- /const --> | $a(234) \le$ <!-- const:new_a_234 -->80601<!-- /const --> |

Selected milestones from our verified witness table ($101 \le k \le 255$; note that this table records the upper bounds yielded by **our** 11 witness sets rather than claiming every row is globally best known — smaller maxima exist elsewhere for some entries, for example Aleznox's [erdosproblemaday.com/submission/5345l4](https://erdosproblemaday.com/submission/5345l4) gives $a(101) \le 7619$ through $a(108) \le 9095$, which should be merged alongside these sets when quoting best-known values):
- $a(101) \le$ <!-- const:new_a_101 -->8007<!-- /const --> (smaller external bound: $7619$ in `/submission/5345l4`), $a(110) \le$ <!-- const:new_a_110 -->9223<!-- /const -->, $a(115) \le$ <!-- const:max_elem_10k -->9867<!-- /const -->
- $a(150) \le$ <!-- const:new_a_150 -->22183<!-- /const -->, $a(156) \le$ <!-- const:new_a_156 -->24359<!-- /const -->, $a(169) \le$ <!-- const:max_elem_30k -->29467<!-- /const -->
- $a(200) \le$ <!-- const:new_a_200 -->62389<!-- /const -->, $a(234) \le$ <!-- const:new_a_234 -->80601<!-- /const -->, $a(250) \le$ <!-- const:new_a_250 -->92993<!-- /const -->, $a(255) \le$ <!-- const:max_elem_100k -->99545<!-- /const -->

## Repository Contents

| File | Description |
|---|---|
| `data/witnesses.json` | All <!-- const:witness_count -->11<!-- /const --> Pareto-optimal explicit squarefree-sumset witnesses and the complete $k = 101 \dots 255$ upper-bound table. SHA-256 prefix: `<!-- const:witnesses_sha256_short -->b0b13c25f66a10a7<!-- /const -->` |
| `verify.py` | Fast (`< 0.5s`) Python 3.9+ stdlib-only exact verifier (exact small-$N$ OEIS baseline + full pairwise squarefree sieve + boundary trial division + `--self-test` / `--planted-fault`). SHA-256 prefix: `<!-- const:verify_sha256_short -->e926f42a3b67b77f<!-- /const -->` |
| `verify_independent.cpp` | Independent zero-dependency C++17 verifier checking **every single** pairwise sum $a + b$ ($a \le b$) by direct integer trial division (zero sieve logic shared with Python). |
| `constants.json` | Machine-readable constant manifest bound to this README. |

## Reproduction & Dual Verification

Both verifiers use exact integer arithmetic only and complete in under 1 second:

```sh
# 1. Python stdlib verifier (baselines + full check + negative controls)
python3 verify.py
python3 verify.py --self-test
python3 verify.py --planted-fault   # exits 10 with VIOLATION:

# 2. Independent C++17 direct trial-division verifier
g++ -O3 -std=c++17 verify_independent.cpp -o verify_independent
./verify_independent data
```

## Credits & Disclosure

- Prior work credits: Erdős & Sárközy (1987), Konyagin (2004), OEIS `A392164`/`A392165` (Leandre Jack, Kevin Russell), Nguyen Trong Nhan (`2wvfme`), Danzper (`syz433`), Nicolás Iglesias Garcia (`a9nfdd`), David Balsa (`tiw6gy`), Bitmatico (`htpmhe`, Zenodo `25579424`), Aleznox ([erdosproblemaday.com/submission/5345l4](https://erdosproblemaday.com/submission/5345l4), `Aleznox/erdos-1109`), and Yi Yu (Zenodo `25014738`).
- Witness discovery used AI-assisted C++17 bitset maximum-clique iterated local search with residue-class profile flips modulo $p^2$ ($p \in \{3, 5, 7, 11, 13, 17, 19\}$) and 1-for-2 swaps. All mathematical claims rest solely on deterministic exact verification of the explicit sets in `data/witnesses.json`.
