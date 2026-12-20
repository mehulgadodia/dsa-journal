---
title: Longest Common Subsequence
topic: Dynamic Programming
date: 2026-12-21
leetcode: https://leetcode.com/problems/longest-common-subsequence/
---

# Longest Common Subsequence

- Link: https://leetcode.com/problems/longest-common-subsequence/
- Recurrence: `dp[i][j]` is the answer for the first `i` chars of `text1` and the first `j` chars of `text2`. If `text1[i-1] == text2[j-1]` then `dp[i][j] = dp[i-1][j-1] + 1`, else `dp[i][j] = max(dp[i-1][j], dp[i][j-1])`. Base case: an empty prefix gives 0.
- Why rolling rows work: row `i` only reads row `i-1` and the cell just written to its left, so keeping two rows and swapping them after each character of `text2` is enough. Size the rows by the shorter string to get the smaller dimension.
- Time: O(n * m), every cell is filled once. Space: O(min(n, m)) for the two rows.
- What tripped me up: this is a subsequence, not a substring, so characters may be skipped and a mismatch does not reset the count to 0 (that reset is the trick for the substring version). Also, swapping the two strings means `text1` must be the shorter one before the loops start.
