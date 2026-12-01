---
title: Monotone Concave 1D/1D DP
documentation_of: ../../Sequence/MonotoneConcave1D1D.hpp
---

Online 1D/1D DP optimization using a monotone stack for problems where the optimal decision index `opt[i]` is **non-increasing** (e.g., concave minimization or convex maximization).

Runs in $O(N \log N)$ time with standard value/selector callbacks (using binary search on transition expiration points), or supports a custom 4-argument `find_split(u, v, l, r)` callback to plug in $O(\log N)$ segment tree binary search (avoiding $O(\log^2 N)$) or $O(1)$ closed-form intersections (achieving $O(N)$).

## Template Parameters & Constructor

```cpp
template<typename F, typename Compare = std::less<>>
struct MonotoneConcave1D1D {
    MonotoneConcave1D1D(int n, F f, Compare comp = Compare(), int r0 = 1);
};
```

* `n`: Number of rows to query ($n \ge 0$). Valid rows are `[r0, r0 + n)`.
* `f`: Supports three call signatures (automatically dispatched via `std::invocable`):
    * **Value function** `f(r, c)`: Returns $M_{r, c}$ at row `r`, column `c`. Compared with `comp(f(r, v), f(r, u))`.
    * **Selector predicate** `select(r, u, v)`: Given $u < v$, returns `true` iff column `v` is strictly better than column `u` in row `r`.
    * **Split finder** `find_split(u, v, l, r)`: Given $u < v$ and half-open `[l, r)` ($l < r$), returns the smallest $x \in [l, r)$ where column `u` is better than or equal to column `v` (i.e., `v` is no longer strictly better than `u`), or `r` if `v` remains strictly better throughout `[l, r)`.
* `comp`: Comparator used for the 2-argument value function. Defaults to `std::less<>()` (finds row minima). Pass `std::greater<>()` to find row maxima.
* `r0`: Starting row index (defaults to `1`):
    * `r0 = 1` (default): rows $1, 2, \dots, n$, where `query(i)` considers columns $j \in [0, i)$.
    * `r0 = 0`: rows $0, 1, \dots, n - 1$, where `query(i)` considers columns $j \in [0, i]$.
    * `r0 = k`: rows $k, k + 1, \dots, k + n - 1$, where `query(i)` considers columns $j \in [0, i - k]$.

---

## Methods

### query

```cpp
int query(int i);
```

* Must be called sequentially for `i = r0, r0 + 1, ..., r0 + n - 1`.
* Automatically pushes column `i - r0` and returns the leftmost optimal column index in `[0, i - r0]` for row `i`.

---

### push / get_argmin

```cpp
void push(int col);
int get_argmin();
```

* Manual interface for irregular column arrival (e.g., skipping columns or pushing multiple columns per row).
* Columns passed to `push(col)` must be strictly increasing, and at least one column must be pushed before the first `get_argmin()`.
* `get_argmin()` returns the optimal column for the next row `cur` and advances `cur`.

---

## Requirements

### Common

* **Online dependency**: Once column $c$ is pushed, comparisons involving $c$ must be evaluable for any row $r \in [\text{cur}, r_0 + n)$.
* **Decreasing decision monotonicity** (`u` overtakes `v` as row increases): For all rows $r_0 < r_1$ and columns $u < v$, if column $u$ is **at least as good as** column $v$ in row $r_0$, then column $u$ must also be **at least as good as** column $v$ in row $r_1$ (equivalently, if `v` is strictly better than `u` in $r_1$, then `v` is strictly better than `u` in $r_0$).
* Ties are broken toward the **smaller** column index.

### Use Case 1: Value Function `f(r, c)`

* For all $r_0 < r_1$ and $u < v$: `comp(f(r1, v), f(r1, u))` $\implies$ `comp(f(r0, v), f(r0, u))`.
* **Row minima** (`comp = std::less<>()`, default):
    * Required: $M_{r_0, u} \le M_{r_0, v} \implies M_{r_1, u} \le M_{r_1, v}$ (equivalently $M_{r_1, u} > M_{r_1, v} \implies M_{r_0, u} > M_{r_0, v}$).
    * Sufficient (concave Monge / inverse quadrangle inequality): $M_{r_0, u} + M_{r_1, v} \ge M_{r_0, v} + M_{r_1, u}$.
* **Row maxima** (`comp = std::greater<>()`):
    * Required: $M_{r_0, u} \ge M_{r_0, v} \implies M_{r_1, u} \ge M_{r_1, v}$ (equivalently $M_{r_1, u} < M_{r_1, v} \implies M_{r_0, u} < M_{r_0, v}$).
    * Sufficient (convex Monge): $M_{r_0, u} + M_{r_1, v} \le M_{r_0, v} + M_{r_1, u}$.

### Use Case 2: Selector Predicate `select(r, u, v)`

* Always invoked with $u < v$ and $r \in [\text{cur}, r_0 + n)$.
* Returns `true` iff column $v$ is **strictly** better than column $u$ in row $r$ (return `false` on ties).
* Required: for all $r_0 < r_1$ and $u < v$, $\text{select}(r_1, u, v) \implies \text{select}(r_0, u, v)$.

### Use Case 3: Custom Split Finder `find_split(u, v, l, r)`

* Always invoked with $u < v$ and half-open `[l, r)` ($l < r$).
* Must return the smallest $x \in [l, r)$ where column $u$ is **better than or equal to** column $v$ (i.e., `v` stops being strictly better than `u`), or `r` if `v` remains strictly better on all of `[l, r)`.
* Directly matches the half-open convention of `SegmentTree::range_left_search(cond, l, r)`.

---

## Example Usage

### 1. Standard 1D/1D Concave Minimization DP

```cpp
// dp[0] = 0; dp[i] = min_{0 <= j < i} (dp[j] + w(j, i)) where w is concave
std::vector<long long> dp(n + 1, 0);
auto f = [&](int i, int j) { return dp[j] + w(j, i); };
MonotoneConcave1D1D solver(n, f);
for (int i = 1; i <= n; ++i) {
    int j = solver.query(i);
    dp[i] = f(i, j);
}
```

### 2. Convex Maximization DP (`std::greater<>()`)

```cpp
std::vector<long long> dp(n + 1, 0);
auto f = [&](int i, int j) { return dp[j] + gain(j, i); };
MonotoneConcave1D1D solver(n, f, std::greater<>());
for (int i = 1; i <= n; ++i) {
    int j = solver.query(i);
    dp[i] = f(i, j);
}
```

### 3. Custom `find_split` with `SegmentTree::range_left_search`

```cpp
// Example: seg stores non-decreasing prefix values (using max_v<long long>),
// and u overtakes (or ties) v at row x iff A[x] >= threshold(u, v).
MonotoneConcave1D1D solver(n, [&](int u, int v, int l, int r) {
    long long th = threshold(u, v);
    return seg.range_left_search([&](const auto &node) {
        return node.val >= th;
    }, l, r);
});
for (int i = 1; i <= n; ++i) {
    int j = solver.query(i);
    dp[i] = eval(i, j);
}
```
