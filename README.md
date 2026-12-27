# Daily DSA

One LeetCode problem a day, in C. Each folder is a single problem: a
standalone `solution.c` and short notes in `notes.md`.

Problem statements are not copied here. Every `notes.md` links to the problem
on LeetCode instead, so the notes stay mine and stay short.

## Layout

```
0001-two-sum/
  solution.c    C solution: the LeetCode signature, plus main() with the
                example tests as asserts, so it runs on its own
  notes.md      idea, complexity, what tripped me up
tools/
  update_index.py   rebuilds the table below
Makefile            compiles and runs a problem
```

Folder names are the zero-padded LeetCode number plus a kebab-case slug:
`0001-two-sum`, `0042-trapping-rain-water`, `0121-best-time-to-buy-and-sell-stock`.
A problem that is not from LeetCode gets a plain kebab-case name with no
number, like `knapsack-01`.

## Build and run

`gcc` and `make` are required (gcc 9 or newer is fine).

```bash
make run FOLDER=0001-two-sum        # compile and run one problem
make 0001-two-sum                   # same thing, shorter
make all                            # every problem, one after another
make                                # list the runnable problems
make clean                          # drop build/
```

Each `solution.c` holds the exact LeetCode C function for that problem
(`twoSum(int *nums, int numsSize, int target, int *returnSize)`,
`maxProfit(int *prices, int pricesSize)`, and so on) and its own `main()`. The
binary goes to `build/<folder>`, which is git-ignored. Everything is compiled
with `-std=c17 -Wall -Wextra -O2`; pass `make CC=clang ...` to use another
compiler.

A `solution.c` must build and print `ok`, which means every assert in `main()`
passed. A file that does not compile is not a solution yet.

## How to add a problem

1. Copy an existing folder and rename it: `0042-trapping-rain-water` (four-digit
   number, kebab-case slug, all lowercase). A problem that is not on LeetCode
   gets just the kebab-case slug, like `knapsack-01`, and shows up after the
   numbered problems in the index.
2. Write `solution.c`: the LeetCode function signature for that problem, a
   short comment at the top naming the approach and its time and space
   complexity, and a `main()` that runs the examples with `assert` and prints
   `ok`.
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
5. `make run FOLDER=0042-trapping-rain-water` and check it prints `ok`.

Folders with no solution file are skipped, so an unfinished problem never breaks
the index. The index links `solution.c`; a folder that still has only an old
`solution.py` is listed too, linked to that file, until it is ported to C.

## Index

<!-- BEGIN PROBLEM INDEX -->
| Number | Problem | Topic | Date | Solution |
| --- | --- | --- | --- | --- |
| 0001 | [Two Sum](https://leetcode.com/problems/two-sum/) | Arrays & Hashing | 2026-12-20 | [solution.c](0001-two-sum/solution.c) |
| 0121 | [Best Time to Buy and Sell Stock](https://leetcode.com/problems/best-time-to-buy-and-sell-stock/) | Arrays / Greedy | 2026-12-20 | [solution.c](0121-best-time-to-buy-and-sell-stock/solution.c) |
| 1143 | [Longest Common Subsequence](https://leetcode.com/problems/longest-common-subsequence/) | Dynamic Programming | 2026-12-21 | [solution.c](1143-longest-common-subsequence/solution.c) |
| - | Dijkstra's Shortest Path | Graphs | 2026-12-27 | [solution.c](dijkstra-01/solution.c) |
| - | 0/1 Knapsack | Dynamic Programming | 2026-12-24 | [solution.c](knapsack-01/solution.c) |
<!-- END PROBLEM INDEX -->
