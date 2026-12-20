---
title: Two Sum
topic: Arrays & Hashing
date: 2026-12-20
leetcode: https://leetcode.com/problems/two-sum/
---

# Two Sum

- Link: https://leetcode.com/problems/two-sum/
- Idea: walk the array once and keep a hash map of `value -> index`. Before storing the current number, check whether `target - number` is already in the map; if it is, both indices are in hand and we are done.
- Why one pass is enough: the pair is found on the second of the two elements, so there is no need for a nested loop or a sorted array.
- Time: O(n), one pass with O(1) map lookups. Space: O(n) for the map.
- What tripped me up: returning the values instead of the indices, and inserting into the map before the lookup, which breaks duplicates like `[3, 3]` (an element would match itself).
