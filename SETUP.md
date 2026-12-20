# Setup

## 1. Create the repo on GitHub

Create a new repo, e.g. `dsa-practice`. Public or private, both work. Do not add
a README, .gitignore or license from the GitHub template; these files replace them.

Then locally:

```bash
git clone git@github.com:<your-username>/dsa-practice.git
cd dsa-practice
```

## 2. Drop these files in

Unzip this scaffold into the repo root (or copy the files across), so you have:

```
README.md
SETUP.md
.gitignore
tools/update_index.py
0001-two-sum/
0121-best-time-to-buy-and-sell-stock/
```

Nothing to install. `tools/update_index.py` uses only the Python 3 standard library.

## 3. Build the index and push

```bash
python3 tools/update_index.py
git add -A
git commit -m "Set up daily DSA repo with index script and two examples"
git push
```

The script rewrites the table between the `<!-- BEGIN PROBLEM INDEX -->` and
`<!-- END PROBLEM INDEX -->` markers in `README.md`, sorted by problem number,
and prints which rows changed. Running it twice in a row prints
"already up to date" and writes nothing.

## 4. The daily loop

1. `cp -r 0001-two-sum 0042-trapping-rain-water` and rename it to today's problem
   (four-digit number, kebab-case slug).
2. Solve it in `solution.py`, then run it: `python3 0042-trapping-rain-water/solution.py`.
3. Fill `notes.md`: the idea in a few lines, time and space complexity, and what
   tripped you up. Keep the front matter (`topic`, `date`) filled in.
4. `python3 tools/update_index.py && git add -A && git commit -m "0042 trapping rain water" && git push`

Done. The README table is the running log.

## Notes

- Folders that do not match `NNNN-kebab-slug` are skipped by the script, so
  scratch folders are safe.
- A folder without `solution.py` is skipped too, so a problem in progress does
  not show up in the index until it is actually solved.
