# Setup

## 1. Create the repo on GitHub

Create a new repo, e.g. `dsa-journal`. Public or private, both work. Do not add
a README, .gitignore or license from the GitHub template; these files replace them.

Then locally:

```bash
git clone git@github.com:<your-username>/dsa-journal.git
cd dsa-journal
```

## 2. Install a C toolchain

You need `gcc` and `make`. Check:

```bash
gcc --version
make --version
```

On Ubuntu/Debian: `sudo apt install build-essential`. On macOS:
`xcode-select --install`. On Windows: use WSL and install `build-essential`
there. Nothing else to install; `tools/update_index.py` uses only the Python 3
standard library.

## 3. Drop these files in

Unzip this scaffold into the repo root (or copy the files across), so you have:

```
README.md
SETUP.md
Makefile
.gitignore
tools/update_index.py
0001-two-sum/
0121-best-time-to-buy-and-sell-stock/
```

## 4. Build the index, check the build, push

```bash
python3 tools/update_index.py
make all
git add -A
git commit -m "Set up daily DSA repo in C with Makefile, index script and two examples"
git push
```

`make all` should compile both examples and print `ok` twice. The index script
rewrites the table between the `<!-- BEGIN PROBLEM INDEX -->` and
`<!-- END PROBLEM INDEX -->` markers in `README.md`, sorted by problem number,
and prints which rows changed. Running it twice in a row prints
"already up to date" and writes nothing.

## 5. The daily loop

1. `cp -r 0001-two-sum 0042-trapping-rain-water` and rename it to today's problem
   (four-digit number, kebab-case slug).
2. Solve it in `solution.c` with the LeetCode signature for that problem, then
   run it: `make run FOLDER=0042-trapping-rain-water`. It should print `ok`.
3. Fill `notes.md`: the idea in a few lines, time and space complexity, and what
   tripped you up. Keep the front matter (`topic`, `date`) filled in.
4. `python3 tools/update_index.py && git add -A && git commit -m "0042 trapping rain water" && git push`

Done. The README table is the running log.

## Notes

- `build/` holds the compiled binaries and is git-ignored, so `git status` stays
  clean after a `make`.
- Folders with no solution file are skipped by the script, so scratch folders
  are safe. A kebab-case folder name without the leading number (`knapsack-01`)
  is indexed as a standalone problem, after the numbered ones.
- A folder without `solution.c` is skipped too, so a problem in progress does
  not show up in the index until it is actually solved. A leftover
  `solution.py` is still indexed, linked to the `.py` file.
