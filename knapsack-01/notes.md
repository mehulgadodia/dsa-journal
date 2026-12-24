---
title: 0/1 Knapsack
topic: Dynamic Programming
date: 2026-12-24
source: GeeksforGeeks 0/1 Knapsack
---

# 0/1 Knapsack

- Source: GeeksforGeeks, "0-1 Knapsack Problem" (the problem statement is not copied here).
- Idea: `dp[i][w]` is the best value from the first `i` items with a bag of size `w`. For each item there are only two choices, leave it out and keep `dp[i-1][w]`, or take it and get `values[i] + dp[i-1][w - weights[i]]`, so the cell is the max of the two. Row 0 (no items) and column 0 (empty bag) are both 0.
- Why the 1D version loops the capacity backwards: `dp[w]` reads `dp[w - weights[i]]`, a cell to its left. Walking down means that cell still holds the previous item's answer, which is what `dp[i-1]` means. Walking up would read a cell that has already been updated for this item, so an item could be taken more than once and the answer would come out as the unbounded knapsack.
- Time: O(n * W), every cell is filled once. Space: O(n * W) for the table, O(W) once only one row is kept.
- What tripped me up: mixing up the item index with the array index (`dp[i]` is `weights[i-1]`, because row 0 is "no items"), and looping the capacity upwards in the 1D version, which quietly turns 0/1 into unbounded knapsack.
