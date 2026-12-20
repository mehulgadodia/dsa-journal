---
title: Best Time to Buy and Sell Stock
topic: Arrays / Greedy
date: 2026-12-20
leetcode: https://leetcode.com/problems/best-time-to-buy-and-sell-stock/
---

# Best Time to Buy and Sell Stock

- Link: https://leetcode.com/problems/best-time-to-buy-and-sell-stock/
- Idea: one pass while remembering the minimum price seen so far. Each day's best trade is "buy at that minimum, sell today", so the answer is the largest `price - min_so_far`.
- Why it works: the minimum is always taken from an earlier day, so a sell can never come before its buy, and no pair of days needs to be checked twice.
- Time: O(n), single pass. Space: O(1), just two numbers.
- What tripped me up: updating the minimum before computing the profit for the same day, which can report a fake trade; and forgetting that a falling price list should return 0, not a negative profit.
