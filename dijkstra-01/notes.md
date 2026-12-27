---
title: Dijkstra's Shortest Path
topic: Graphs
date: 2026-12-27
source: CLRS, chapter 24 (Single-Source Shortest Paths)
---

# Dijkstra's Shortest Path

- Problem: given a weighted graph with non-negative edge weights and one source node, find the cheapest total weight of a path from the source to every other node. Not on LeetCode, so it is a standalone folder like `knapsack-01`. The problem statement is not copied here; the reference is CLRS chapter 24.
- Idea: keep a `dist[]` array, `INF` everywhere except `dist[source] = 0`. Repeatedly pick the unsettled node `u` with the smallest `dist[u]`, mark it settled (its distance is final), then relax every edge `u -> v` of weight `w`: if `dist[u] + w < dist[v]`, lower `dist[v]` to that and set `parent[v] = u`. `parent[]` is what lets you print the actual path by walking backwards from the target. With this simple scan for the minimum the selection costs O(V) per step, so O(V^2) overall, which is fine for small graphs; a binary heap gives O((V + E) log V).
- Why settling the smallest is safe: edge weights are never negative, so any route that leaves an unsettled node already costs at least as much as that node's estimate, and adding more edges only makes it longer. One negative edge breaks exactly this argument.
- Time: O(V^2) with the array scan (O((V + E) log V) with a heap). Space: O(V^2) for the adjacency matrix, O(V) for `dist` and `parent`.
- Where it can go wrong:
  - Negative edge weights: "settled means final" becomes false and the answer can come out too large. Bellman-Ford handles those.
  - Unreachable nodes stay at `INF`; adding an edge weight to `INF` overflows if `INF` is `INT_MAX`, so the relax step has to skip them (this file breaks out once no finite node is left unsettled).
  - A `0` in the adjacency matrix means "no edge" here, so a real 0-weight edge would disappear. A sentinel or an edge list avoids that.
  - Greedy is not enough: taking the cheapest edge out of the current node can pick an expensive direct edge over a chain of cheap ones, which is what test 3 in `solution.c` checks.
  - Reading distances in settlement order: a node can be reached the long way first and relaxed down later, so `dist[]` is only final once every node has been settled.
- What tripped me up: forgetting to skip already-settled nodes when relaxing, and treating the graph as undirected when the input is actually one-directional.
