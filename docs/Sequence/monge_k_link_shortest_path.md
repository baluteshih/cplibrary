---
title: Fixed-Link Shortest Path in Monge Graphs
documentation_of: ../../Sequence/monge_k_link_shortest_path.hpp
---

Deterministic $O(n \log(h + 2))$-time, $O(n)$-space algorithm (Chi & Lian 2026, Theorem 1.2) for finding an optimal source-to-sink path $0 = v_0 < v_1 < \dots < v_k = n$ with **exact** edge count $k$ in a Monge DAG, where $h = \min\{k - 1, n - k\}$.

Unlike WQS binary search (Aliens trick), this algorithm is **strongly polynomial** (independent of weight magnitudes, no slope bounds to guess) and directly reconstructs an exact $k$-edge optimal path even in the presence of collinear points / ties.

## monge_k_link_shortest_path

```cpp
template<
    bool minimize = true,
    typename SumT = void,  // 2 * n * W (defaults to decltype(w(0, 1)))
    typename CalcT = void, // 3 * n^2 * W (defaults to SumT)
    typename WFn
>
auto monge_k_link_shortest_path(int n, int k, WFn &&w);
```

* `minimize`: `true` (default) minimizes total path weight on a concave Monge graph; `false` maximizes total path weight on a convex Monge graph.
* `SumT`: Type for path weights, weight differences, and edge charges $c$. Defaults to the return type of `w(0, 1)`. If $|w(i, j)| \le W$, `SumT` must accommodate up to **$2 n W$** (or $n W$ when $w \ge 0$).
* `CalcT`: Type for charged DP distances $w(P) + r \cdot c$ inside `LARSCH`. Defaults to `SumT`. Must accommodate up to **$3 n^2 W$** (or $n^2 W$ when $w \ge 0$).
* `n`, `k`: Graph has $n + 1$ vertices $0, 1, \dots, n$ ($n \ge 1$) and target edge count $1 \le k \le n$.
* `w`: Callable `w(i, j)` returning the finite edge weight of $i \to j$ for any $0 \le i < j \le n$ in $O(1)$ time.
* $O(n \log(\min\{k - 1, n - k\} + 2))$ time and $O(n)$ space.

Returns `std::pair<SumT, std::vector<int>>` containing `{optimal_weight, path}`, where `path` has length $k + 1$ with `path.front() == 0` and `path.back() == n`.

---

## monge_path_exchange

```cpp
std::vector<int> monge_path_exchange(
    const std::vector<int> &a,
    const std::vector<int> &b,
    int r
);
```

* Lemma 3.4 helper: given two shortest paths `a` ($p$ edges) and `b` ($q$ edges) between the same endpoints in $G_c$ (a concave Monge graph with charge $c$), constructs a shortest path in $G_c$ with exactly $r$ edges ($p \le r \le q$).
* $O(q)$ time and space. Useful standalone when reconstructing exact $k$-edge solutions from extreme paths (e.g., alongside WQS binary search).

---

## Requirements

### Common

* **Exact arithmetic**: The algorithm relies on exact ties between adjacent edge counts in $G_c$. Use exact integer types (choosing `SumT` and `CalcT` wide enough to prevent overflow; e.g., `long long` / `__int128`). Floating-point types may break tie invariants due to rounding error.
* `1 <= k <= n` and `w(i, j)` is finite for all `0 <= i < j <= n`.

### Use Case 1: Minimization (`minimize = true`, default)

* `w` must satisfy the **concave Monge** (quadrangle) inequality for all $0 \le a < b < c < d \le n$:

  $$w(a, c) + w(b, d) \le w(a, d) + w(b, c)$$

### Use Case 2: Maximization (`minimize = false`)

* `w` must satisfy the **convex Monge** inequality for all $0 \le a < b < c < d \le n$:

  $$w(a, c) + w(b, d) \ge w(a, d) + w(b, c)$$

---

## Example Usage

### 1. Partitioning into $k$ Segments (Default Types)

```cpp
// Partition x[0..n-1] into k segments minimizing sum of (x[r] - x[l])^2
// Here 3 * n^2 * W fits in long long
auto w = [&](int l, int r) -> long long {
    long long d = x[r] - x[l];
    return d * d;
};
auto [cost, path] = monge_k_link_shortest_path(n, k, w);
// path = {0, v_1, ..., v_{k-1}, n}; segments are [path[i], path[i + 1])
```

### 2. Large Weights (Explicit `SumT` and `CalcT`)

```cpp
// n <= 2e5, |w(i, j)| <= 1e9:
// SumT: 2 * n * W <= 4e14 -> long long
// CalcT: 3 * n^2 * W <= 1.2e20 -> __int128
auto [cost, path] = monge_k_link_shortest_path<true, long long, __int128>(n, k, w);
```

### 3. Maximization (`minimize = false`)

```cpp
// Convex Monge weight w(a, c) + w(b, d) >= w(a, d) + w(b, c)
auto [best_gain, path] = monge_k_link_shortest_path<false, long long, __int128>(n, k, gain);
```
