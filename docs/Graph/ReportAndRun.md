---
title: Report-and-Run
documentation_of: ../../Graph/ReportAndRun.hpp
---

Find the nearest reachable vertices from every source in a directed graph with nonnegative weights. The source counts as the first vertex. Ties prefer fewer edges, then a smaller target ID. Arithmetic must preserve the order of path lengths under addition. In particular, rounding floating-point sums can affect this order. Reserve `numeric_limits<T>::max()` for infinity.

```cpp
ReportAndRun<long long> g(4);
g.add_edge(0, 1, 3);
g.add_edge(1, 2, 0);
g.add_edge(0, 3, 5);
g.solve(3);                  // nearest[0] = { {0, 0}, {1, 3}, {2, 3} }
auto p = g.path(0, 2);       // {0, 1, 2}
auto e = g.path(0, 2, false); // {0, 1}, original edge IDs
g.solve();                   // dis[0][3] = 5, parent_edge[0][3] = 2
```

Each call replaces the previous results. After `solve(k)`, `has_path(s,t)` tests membership in `nearest[s]`. The path is empty for omitted or unreachable targets. With `solve()`, the two dense matrices contain all distances and last edges, using $-1$ for a missing edge.

## Complexity

Let $D$ be the maximum out-degree, counting parallel arcs and self-loops. For $1\le k\le n$, both modes use the same [Report-and-Run](https://arxiv.org/abs/2612.03886) rounds. Only the scheduling of additional reports changes.

| Condition | Scheduling | Time | Space |
| --- | --- | --- | --- |
| $D\le\lfloor\log_2 n\rfloor+1$ | Decreasing stacks and a LIFO worklist | $O(k(n+m)(1+D))$ | $O(m+nk(1+D))$ |
| Larger $D$ | One pending label per source in `std::set` | $O(k(n+m)\log(n+1))$ | $O(m+nk)$ |

For constant maximum out-degree, time and space are $O(nk)$ even if the in-degree is unbounded. Sparse rows assume average constant-time hashing. For `solve()`, substitute $k=n$ and use direct indexing. The cutoff is `std::bit_width(unsigned(n))` to balance the two time bounds. No operation depends on the bit width of a distance.

Requests above $n$ are capped at $n$. A request for zero returns $n$ empty rows.

## Report and Run

At the start of round $r$, let $S_s$ contain the first $r$ vertices from $s$ or all reachable vertices if fewer. A cursor on each arc $s\to u$ skips entries of the ordered list of $u$ that are already in $S_s$.

- If the cursor finds $t$, prepend the arc to the stored path from $u$ to $t$ and offer that path to $s$.
- If the cursor reaches the end and both lists have length $r$, then $S_s=S_u$. Register $s$ to receive additional reports from $u$.
- Otherwise the arc has no new target to offer.

An additional report sends the last edge $x\to t$ of the current candidate at $u$. If $x$ is settled at $s$, append that edge to the stored path from $s$ to $x$. This gives a fixed candidate key for each source and last edge. All sources settle their best candidates together after reporting finishes.

To see why these reports suffice, follow a minimum-hop shortest path to the true next target $t$ of $s$. For its first arc $s\to u$, every vertex ranked before $t$ at $u$ is already in $S_s$, since prepending the arc preserves the order. If $t$ is settled at $u$, the cursor finds it. Otherwise $S_s=S_u$ and $t$ is next at $u$. Any optimal path from $u$ to $t$ gives an optimal path after prepending the arc. Its last edge starts at a vertex already settled at $s$, since every proper prefix has a smaller (distance, hops) pair. This also proves that the stored last edges reconstruct a shortest path.

## Scheduling

Each cursor advances at most $k$ times in total. In stack mode an offer must strictly improve the top. An entry leaves the stack only when its target is settled, so the same key for that target cannot be pushed again. Per source there are at most $kD$ initial candidate keys from its outgoing cursors and at most $kD$ additional keys from edges leaving its settled vertices. Each push and the first activation in a round can cause one scan of the source's incoming dependencies. Summing over sources gives the stated bound.

In ordered mode, process pending sources by (distance, hops). Along the chain of reports establishing a true next answer, this pair strictly increases even on zero-weight arcs. The smallest true answer still awaiting a report must therefore already have its exact candidate, including the target ID. Since all candidates represent actual paths, the minimum pending pair is final. Each source sends at most one report per round and each dependency is scanned at most once, with $O(\log(n+1))$ time per set update.
