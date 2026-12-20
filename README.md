# Daily DSA

One LeetCode problem a day, in Python. Each folder is a single problem: a
clean solution in `solution.py` and short notes in `notes.md`.

Problem statements are not copied here. Every `notes.md` links to the problem
on LeetCode instead, so the notes stay mine and stay short.

## Layout

```
0001-two-sum/
  solution.py   Python 3 solution, docstring names the approach
  notes.md      idea, complexity, what tripped me up
tools/
  update_index.py   rebuilds the table below
```

Folder names are the zero-padded LeetCode number plus a kebab-case slug:
`0001-two-sum`, `0042-trapping-rain-water`, `0121-best-time-to-buy-and-sell-stock`.

## How to add a problem

1. Copy an existing folder and rename it: `0042-trapping-rain-water` (four-digit
   number, kebab-case slug, all lowercase).
2. Write `solution.py`: a clean Python 3 solution with a short docstring that
   names the approach and its time and space complexity.
3. Write `notes.md`, starting with the front-matter block:

   ```markdown
   ---
   title: Trapping Rain Water
   topic: Two Pointers
   date: 2026-12-21
   leetcode: https://leetcode.com/problems/trapping-rain-water/
   ---
   ```

   Only `topic` and `date` are required. `title` defaults to the folder slug and
   `leetcode` defaults to the first LeetCode URL found in the notes.
4. Run `python3 tools/update_index.py` from the repo root. It rewrites the table
   below, sorted by problem number, and prints what changed.

Folders that do not match the naming pattern are skipped, so a scratch folder or
an unfinished problem never breaks the index.

## Index

<!-- BEGIN PROBLEM INDEX -->
| Number | Problem | Topic | Date | Solution |
| --- | --- | --- | --- | --- |
| 0001 | [Two Sum](https://leetcode.com/problems/two-sum/) | Arrays & Hashing | 2026-12-20 | [solution.py](0001-two-sum/solution.py) |
| 0121 | [Best Time to Buy and Sell Stock](https://leetcode.com/problems/best-time-to-buy-and-sell-stock/) | Arrays / Greedy | 2026-12-20 | [solution.py](0121-best-time-to-buy-and-sell-stock/solution.py) |
<!-- END PROBLEM INDEX -->
