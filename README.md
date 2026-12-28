# Rotation Lengths in Random Stable Marriage

A Half-Normal Limit Law

**Work in progress.** The latest version is always in this repository: check here for updates.

Tohid Atashbar. Version 1.1, 28 December 2026. Not yet peer reviewed.

DOI: https://doi.org/10.5281/zenodo.25728921 (all versions); https://doi.org/10.5281/zenodo.25729610 (Version 1.1); https://doi.org/10.5281/zenodo.25728922 (Version 1.0)

In plain words: take equally many men and women, each with a random ranking of the other side. A matching is stable if no two people prefer each other to their partners. There are usually many stable matchings, and one gets from one to the next by a rotation: a group of couples in which every man passes to the partner of the next man. How many couples does a typical rotation replace? We show that for n couples the number is of the order of the square root of n, and that its distribution, on that scale, is the right half of a bell curve (the half-normal law). The mean is about √(n/π) couples: about 18 for a thousand couples in the limit formula. This law was predicted by the simulations of Oméro, Dzierzawa, Marsili and Zhang (1997, Section V). The curve drawn in Figure 3 of that paper is the limit density proved here.

Search terms: stable marriage, stable matching, rotations, random preferences, half-normal, limit law, deferred acceptance, number of stable pairs.

## Abstract

A rotation is a single step between adjacent stable matchings. We study the length of a uniformly selected distinct rotation when all preference orders are independent and uniform. We obtain a local limit with density 2 exp(−x²)/√π on the scale √n, which is the curve drawn through the 1997 simulations of Oméro, Dzierzawa, Marsili and Zhang. In probability, the number of rotations is asymptotic to √(πn) log n, and the average rotation changes √(n/π) couples. The factor exp(−r²/n) is already in an upper bound of Pittel (1992) for the probability that some rotation has length r, and the order √n log n of the number of rotations is due to Cowgill (2026). We add the count at each length with its constant, the constant √π, the mean length and the limit law. We use two partial explorations, one from each optimal matching. During an exploration a receiver on the active path typically has two acceptable insertion positions in her proposal history. The resulting factor of two determines the exponent in the distribution. We control omitted and repeated rotations by counting cycles of mutually highly ranked pairs. The results are not yet peer reviewed.

## Contents

- `paper/`: the text (`rotation_lengths_in_random_stable_marriage.pdf`), its LaTeX source, one file with the reference list inside, and the figure `rotation_law.pdf`.
- `code/`: the simulation program, the scripts, the simulated data and the summary table.
- `CHANGES.md`: what each version added.

To rebuild the PDF, run `pdflatex` three times on the `.tex` file in `paper/`.

## Results and their status

The model has n men and n women with independent and uniformly random preference orders. Every rotation is counted once. All statements are limits as n grows, with natural logarithms.

1. For every length r from 2 to n, the number of rotations of length r, divided by log n, is close to 2 exp(−r²/n). The mean absolute error tends to zero uniformly in r (Theorem 1). *Proved.*
2. The total number of rotations is asymptotic to √(πn) log n, in mean (Theorem 1). *Proved; the order √n log n is due to Cowgill (2026).* The sum of the lengths is asymptotic to n log n, in mean. *Proved, but not new as a consequence of known results: it follows from Theorem 2.1 of Pittel (1992), as the paper explains.*
3. The length of a uniformly chosen rotation, divided by √n, has in the limit the half-normal density 2 exp(−x²)/√π. The mean length is asymptotic to √(n/π) in probability (Corollary 2). *Proved.*
4. Simulations from n = 100 to n = 4000 compare finite markets with these limits. *Computed; not part of the proof.*

## What is known and is used as such

The rotation theorem, which says that every chain of steps from the men's optimum to the women's optimum uses the same rotations, is due to earlier work (Irving and Leather 1986; Gusfield 1987; Gusfield and Irving 1989). Apart from the random starting points and the stopping times, the search used in the proof is the algorithm of Gusfield (1985, 1987) for finding all rotations. The limit density and the scaling with √n were predicted by the simulations of Oméro, Dzierzawa, Marsili and Zhang (1997). Knuth, Motwani and Pittel (1990) and Pittel (1992) studied how many stable partners one person has; the expected number of stable pairs, about n log n, is in Pittel (1992). His Theorem 5.1 has the factor exp(−r²/n) in an upper bound for the probability that some rotation has length r; Pittel (2019) has such a bound for unequal sides. The order √n log n for the number of rotations, each counted once, with a bound with the factor exp(−r²/(16n)) on their lengths, is due to Cowgill (2026, https://github.com/bocowgill/lennon-pittel). Cowgill and Cook (2026) and Ndiaye, Norin and Vetta (2021) have related results, which the paper describes.

What this text adds is the local count with its constant, the constant √π for the number of rotations, the mean length √(n/π) and the half-normal limit law.

## Limits

The statements concern equally many men and women, complete strict lists and independent uniform orders. They do not give simultaneous relative accuracy in sparsely populated tail bins, and they do not give the law of the longest rotation. The total counts approach their limits slowly: at n = 4000 the average sum of the lengths is only 0.473 times n log n.

## How to run the programs

The proofs are in the paper. The programs need g++ with C++17 support, Bash, Python 3.10 or later and the packages in `requirements.txt` (NumPy and Matplotlib). No program needs a network connection.

To repeat the whole simulation in a temporary folder and compare it with the saved data:

```
cd code
python3 -m pip install -r requirements.txt
python3 check.py
```

To rebuild the data, the table and the figure in the current folder, which overwrites the saved files:

```
cd code
bash run.sh
python3 analyse.py
```

`check.py` compares the data files and the table byte for byte. It expects Unix line ends; on Windows use `check_portable.py`, which compares the contents, with the folder of the compiler first in the PATH. The random numbers come from a fixed generator (mt19937_64, seed 99731 + n for size n).

| File | What it is |
|---|---|
| `simulate.cpp` | lists all rotations of random markets; without arguments it compares the lengths with direct enumeration of all stable matchings for small markets and with the search from the other side |
| `run.sh` | compiles `simulate.cpp` and writes the files in `data/` |
| `analyse.py` | reads `data/` and writes `summary.csv` and the figure `rotation_law.pdf` |
| `check.py` | repeats everything in a temporary folder and compares with the saved files |
| `check_portable.py` | the same as `check.py`, comparing the contents and not the bytes, for Windows |
| `SHA256SUMS` | check sums of the files in `code/` |
| `data/n100.csv` to `data/n4000.csv` | one line per market: n, the number of the market from zero, then the sorted lengths of its rotations; no header |
| `data/validation.txt` | the saved output of the comparison for small markets |
| `summary.csv` | the numbers of the table in the paper |

## How this work was carried out

The modeling work in this paper was carried out by the author with the use of three AI systems, Astra 6.3 (OpenAI), and Claude Fable 5.2 and Claude Opus 5.6 (Anthropic), along with his own AI modeling tool, Economic Modeling Studio ("The Studio"), https://github.com/tatashbar/Economic-Modeling-Studio, under the author's direction and step-by-step guidance. The author chose the problem, directed the work at each stage, decided which results to pursue and set the standards of verification. Under that direction the statements, their proofs, the programs and the text were obtained with these systems. The theorem is proved by written arguments. The simulations compare finite samples with the limit and are not part of the proof. The simulation was run again for Version 1.0 for all six sizes and reproduced the saved data and the summary table. The figure was regenerated with a wider axis. A separate check of the whole text, part by part, led to small additions to the wording, a corrected figure and further credits to earlier work. The author is responsible for the content and for any errors. The results have not yet been peer reviewed.

The views expressed in this paper are those of the author and do not necessarily represent the views of the IMF, its Executive Board, or IMF management.

## Licence

Text, figure, data and saved outputs: CC BY 4.0. Programs: MIT. See `LICENSE`.

## How to cite

Atashbar, T. (2026). *Rotation Lengths in Random Stable Marriage: A Half-Normal Limit Law.* Version 1.1, 28 December 2026. https://doi.org/10.5281/zenodo.25729610. https://github.com/tatashbar/rotation-lengths-random-stable-marriage. See `CITATION.cff`.

> This repository is part of the **experiments** I run in [my AI Studio](https://github.com/tatashbar/Economic-Modeling-Studio) using different AI models. I choose each problem, propose an approach, and guide the work step by step. I follow the main reasoning and decide whether to accept it, reject it, or suggest an alternative. I generally review the text and code at a high level, looking more closely when needed. So if you ask me about a specific detail later, I'll probably need to revisit it to refresh my memory. Any errors are mine. The results have not yet been peer reviewed.
