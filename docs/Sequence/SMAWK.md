---
title: SMAWK
documentation_of: ../../Sequence/SMAWK.hpp
---

Computes the leftmost optimal column index for every row of an $N \times M$ totally monotone implicit matrix in $O(N + M)$ time.

## SMAWK

```cpp
template<typename F, typename Compare = std::less<>>
std::vector<int> SMAWK(int n, int m, F &&f, Compare comp = Compare());
```

* `n`, `m`: Matrix dimensions ($n \ge 0$, $m \ge 0$; requires $m > 0$ when $n > 0$). Indices are $0$-based.
* `f`: Supports two call signatures (automatically dispatched via `std::invocable`):
    * **Value function** `f(r, c)`: Returns the value $M_{r, c}$ at row `r`, column `c`. Compared with `comp(f(r, v), f(r, u))`.
    * **Selector predicate** `select(r, u, v)`: Given $u < v$, returns `true` iff column `v` is strictly better than column `u` in row `r`. Useful for partial/banded domains without magic `INF` sentinels.
* `comp`: Comparator used when `f` is a 2-argument value function. Defaults to `std::less<>()` (finds row minima). Pass `std::greater<>()` to find row maxima.
* $O(N + M)$ time and $O(N + M)$ space (calls `f` / `select` $O(N + M)$ times).

Returns a `std::vector<int>` `ans` of length `n`, where `ans[i]` is the smallest column index achieving the optimal value in row `i`.

---

## Requirements

### Common

* Matrix dimensions satisfy $n \ge 0$, $m \ge 0$, and $m > 0$ whenever $n > 0$.
* **Total monotonicity**: For all rows $r_0 < r_1$ and columns $u < v$, if column $v$ is **strictly better** than column $u$ in row $r_0$, then column $v$ must also be **strictly better** than column $u$ in row $r_1$.
* Ties are broken toward the **smaller** column index, so the returned `ans[r]` is guaranteed to be non-decreasing in `r`.

### Use Case 1: Value Function `f(r, c)`

* For all $r_0 < r_1$ and $u < v$: `comp(f(r0, v), f(r0, u))` $\implies$ `comp(f(r1, v), f(r1, u))`.
* **Row minima** (`comp = std::less<>()`, default):
    * Required: $M_{r_0, u} > M_{r_0, v} \implies M_{r_1, u} > M_{r_1, v}$ (equivalently $M_{r_1, u} \le M_{r_1, v} \implies M_{r_0, u} \le M_{r_0, v}$).
    * Sufficient (convex Monge / quadrangle inequality): $M_{r_0, u} + M_{r_1, v} \le M_{r_0, v} + M_{r_1, u}$.
* **Row maxima** (`comp = std::greater<>()`):
    * Required: $M_{r_0, u} < M_{r_0, v} \implies M_{r_1, u} < M_{r_1, v}$ (equivalently $M_{r_1, u} \ge M_{r_1, v} \implies M_{r_0, u} \ge M_{r_0, v}$).
    * Sufficient (concave Monge): $M_{r_0, u} + M_{r_1, v} \ge M_{r_0, v} + M_{r_1, u}$.

### Use Case 2: Selector Predicate `select(r, u, v)`

* Always invoked with $0 \le r < n$ and $0 \le u < v < m$.
* Must return `true` iff column $v$ is **strictly** better than column $u$ in row $r$ (return `false` on ties), consistent with a valid ordering on columns in row $r$.
* Required: for all $r_0 < r_1$ and $u < v$, $\text{select}(r_0, u, v) \implies \text{select}(r_1, u, v)$.

---

## Example Usage

### 1. Row Minima (Default)

```cpp
// M[r][c] is convex Monge; find leftmost argmin for each row
auto ans = SMAWK(n, m, [&](int r, int c) {
    return cost(r, c);
});
```

### 2. Row Maxima

```cpp
// M[r][c] is concave Monge (M[r0][u] + M[r1][v] >= M[r0][v] + M[r1][u])
auto ans = SMAWK(n, m, [&](int r, int c) {
    return gain(r, c);
}, std::greater<>());
```

### 3. Partial / Banded Domain with `select(r, u, v)`

When valid columns for row `r` form a monotonic interval $[L(r), R(r)]$ (e.g., min-plus convolution $c_i = \min_{j} (a_{i - j} + b_j)$ where $a$ is convex):

```cpp
// a (size n) is convex, b (size m) is arbitrary
// Valid j for row i: max(0, i - n + 1) <= j <= min(m - 1, i)
auto argmin = SMAWK(n + m - 1, m, [&](int i, int u, int v) {
    // u < v is guaranteed
    if (i - u >= n) return true;  // u is out of range on the left
    if (i - v < 0) return false;  // v is out of range on the right
    return a[i - v] + b[v] < a[i - u] + b[u];
});
```
