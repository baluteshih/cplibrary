---
title: LARSCH
documentation_of: ../../Sequence/LARSCH.hpp
---

Simplified LARSCH algorithm (noshi91's version) for computing the leftmost optimal column index for each row of a lower-triangular totally monotone matrix **online** in $O(N)$ total time.

Designed for online 1D/1D DP transitions of the form $dp[i] = \text{opt}_{0 \le j < i}\, f(i, j)$, where column $j$ only becomes available after $dp[j]$ is computed, while $f(r, j)$ can be evaluated for any future row $r > j$ once column $j$ is finalized.

## Template Parameters & Constructor

```cpp
template<typename F, typename Compare = std::less<>>
struct LARSCH {
    LARSCH(int n, F f, Compare comp = Compare(), int r0 = 1);
};
```

* `n`: Number of rows to query ($n \ge 0$).
* `f`: Supports two call signatures (automatically dispatched via `std::invocable`):
    * **Value function** `f(r, c)`: Returns the value $M_{r, c}$ at row `r`, column `c`. Compared with `comp(f(r, v), f(r, u))`.
    * **Selector predicate** `select(r, u, v)`: Given $u < v$, returns `true` iff column `v` is strictly better than column `u` in row `r`.
* `comp`: Comparator used when `f` is a 2-argument value function. Defaults to `std::less<>()` (finds row minima). Pass `std::greater<>()` to find row maxima.
* `r0`: Starting row index (defaults to `1`). Row `k` ($0 \le k < n$) corresponds to external row `r0 + k`:
    * `r0 = 1` (default): rows $1, 2, \dots, n$, where `query(i)` considers columns $j \in [0, i)$.
    * `r0 = 0`: rows $0, 1, \dots, n - 1$, where `query(i)` considers columns $j \in [0, i]$.
    * `r0 = k`: rows $k, k + 1, \dots, k + n - 1$, where `query(i)` considers columns $j \in [0, i - k]$.
* $O(\log N)$ construction time, $O(N)$ total time and space across all queries.

---

## Methods

### query

```cpp
int query(int i);
```

* Must be called sequentially for `i = r0, r0 + 1, ..., r0 + n - 1`.
* Automatically pushes column `i - r0` and returns the leftmost optimal column index in `[0, i - r0]` for row `i`.
* Amortized $O(1)$ time per call ($O(N)$ total).

---

### push / get_argmin

```cpp
void push(int col);
int get_argmin();
```

* Lower-level manual interface for non-standard column arrival patterns (e.g., skipping invalid columns or pushing multiple columns between rows).
* Columns passed to `push(col)` must be strictly increasing, and at least one column must be pushed before the first `get_argmin()` call.
* `get_argmin()` answers the next row `r0 + cur` among all columns pushed so far.
* Amortized $O(1)$ time per call.

---

## Requirements

### Common

* **Online dependency**: Once column $c$ is pushed (via `query` or `push`), `f(r, c)` (or `select(r, u, c)`) must be evaluable for **any** row $r$ at or after the current row (including future rows $r \ge \text{cur\_row}$).
* **Total monotonicity**: For all rows $r_0 < r_1$ and columns $u < v$, if column $v$ is **strictly better** than column $u$ in row $r_0$, then column $v$ must also be **strictly better** than column $u$ in row $r_1$.
* Ties are broken toward the **smaller** column index, so the returned optimal column index is guaranteed to be non-decreasing across rows.

### Use Case 1: Value Function `f(r, c)`

* For all $r_0 < r_1$ and $u < v$: `comp(f(r0, v), f(r0, u))` $\implies$ `comp(f(r1, v), f(r1, u))`.
* **Row minima** (`comp = std::less<>()`, default):
    * Required: $M_{r_0, u} > M_{r_0, v} \implies M_{r_1, u} > M_{r_1, v}$ (equivalently $M_{r_1, u} \le M_{r_1, v} \implies M_{r_0, u} \le M_{r_0, v}$).
    * Sufficient (convex Monge / quadrangle inequality): $M_{r_0, u} + M_{r_1, v} \le M_{r_0, v} + M_{r_1, u}$.
* **Row maxima** (`comp = std::greater<>()`):
    * Required: $M_{r_0, u} < M_{r_0, v} \implies M_{r_1, u} < M_{r_1, v}$ (equivalently $M_{r_1, u} \ge M_{r_1, v} \implies M_{r_0, u} \ge M_{r_0, v}$).
    * Sufficient (concave Monge): $M_{r_0, u} + M_{r_1, v} \ge M_{r_0, v} + M_{r_1, u}$.

### Use Case 2: Selector Predicate `select(r, u, v)`

* Always invoked with pushed columns $u < v$ and a row $r$ at or after the current row.
* Must return `true` iff column $v$ is **strictly** better than column $u$ in row $r$ (return `false` on ties), consistent with a valid ordering on columns in row $r$.
* Required: for all $r_0 < r_1$ and $u < v$, $\text{select}(r_0, u, v) \implies \text{select}(r_1, u, v)$.

---

## Example Usage

### 1. Standard 1D/1D Minimization DP ($0 \le j < i$)

```cpp
// dp[0] = 0; dp[i] = min_{0 <= j < i} (dp[j] + w(j, i)) for i = 1..n
std::vector<long long> dp(n + 1, 0);
auto f = [&](int i, int j) { return dp[j] + w(j, i); };
LARSCH larsch(n, f);
for (int i = 1; i <= n; ++i) {
    int j = larsch.query(i);
    dp[i] = f(i, j);
}
```

### 2. Maximization DP (`std::greater<>()`)

```cpp
// dp[0] = 0; dp[i] = max_{0 <= j < i} (dp[j] + gain(j, i)) where gain is concave Monge
std::vector<long long> dp(n + 1, 0);
auto f = [&](int i, int j) { return dp[j] + gain(j, i); };
LARSCH larsch(n, f, std::greater<>());
for (int i = 1; i <= n; ++i) {
    int j = larsch.query(i);
    dp[i] = f(i, j);
}
```

### 3. Delayed Transition ($0 \le j \le i - k$)

```cpp
// dp[0..k-1] initialized; for i = k..n: dp[i] = min_{0 <= j <= i - k} (dp[j] + w(j, i))
auto f = [&](int i, int j) { return dp[j] + w(j, i); };
LARSCH larsch(n - k + 1, f, std::less<>(), k);
for (int i = k; i <= n; ++i) {
    int j = larsch.query(i); // automatically pushes column i - k
    dp[i] = f(i, j);
}
```

### 4. Custom `select(r, u, v)` (e.g., Aliens Trick Tie-Breaking)

```cpp
// Minimize (cost, count) pair: compare cost first, break ties by smaller count
std::vector<std::pair<long long, int>> dp(n + 1, {0, 0});
auto val = [&](int i, int j) {
    return std::make_pair(dp[j].first + w(j, i) + penalty, dp[j].second + 1);
};
LARSCH larsch(n, [&](int i, int u, int v) {
    return val(i, v) < val(i, u);
});
for (int i = 1; i <= n; ++i) {
    int j = larsch.query(i);
    dp[i] = val(i, j);
}
```
