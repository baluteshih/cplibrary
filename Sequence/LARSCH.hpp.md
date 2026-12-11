---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: Sequence/monge_k_link_shortest_path.hpp
    title: Fixed-Link Shortest Path in Monge Graphs
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/0_custom/LARSCH.test.cpp
    title: test/0_custom/LARSCH.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/0_custom/monge_k_link_shortest_path.test.cpp
    title: test/0_custom/monge_k_link_shortest_path.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://noshi91.hatenablog.com/entry/2023/02/18/005856
  bundledCode: "#line 2 \"Sequence/LARSCH.hpp\"\n\n// source: https://noshi91.hatenablog.com/entry/2023/02/18/005856\n\
    \n// Online O(n) row-optima for lower-triangular totally monotone matrix.\n//\
    \ Supports both:\n// - f(r, c): value function, compared by comp (default std::less<>\
    \ -> leftmost min)\n// - select(r, u, v): for u < v, returns true iff v is strictly\
    \ better than u in row r\n// Default (r0 = 1): query(i) for i = 1..n returns leftmost\
    \ argopt in [0, i).\ntemplate<typename F, typename Compare = std::less<>>\nstruct\
    \ LARSCH {\n    struct Node {\n        int r0, step, n, cur = 0, pushed = 0, state\
    \ = 0;\n        std::vector<int> cols;\n        Node(int _r0, int _step, int _n)\
    \ : r0(_r0), step(_step), n(_n) {}\n    };\n    F f;\n    Compare comp;\n    std::vector<Node>\
    \ nodes;\n\n    LARSCH(int _n, F _f, Compare _comp = Compare(), int _r0 = 1)\n\
    \        : f(std::move(_f)), comp(std::move(_comp)) {\n        assert(_n >= 0);\n\
    \        for (int r0 = _r0, step = 1, rn = _n; rn > 0; rn /= 2) {\n          \
    \  nodes.emplace_back(r0, step, rn);\n            if (rn == 1) break;\n      \
    \      r0 += step, step *= 2;\n        }\n    }\n\n    bool select(int r, int\
    \ u, int v) {\n        if constexpr (std::invocable<F&, int, int, int>) return\
    \ f(r, u, v);\n        else return comp(f(r, v), f(r, u));\n    }\n\n    void\
    \ push_at(int d, int x) {\n        auto &nd = nodes[d];\n        while (int(nd.cols.size())\
    \ > nd.pushed &&\n               select(nd.r0 + (nd.cur + int(nd.cols.size())\
    \ - 1 - nd.pushed) * nd.step, nd.cols.back(), x))\n            nd.cols.pop_back();\n\
    \        if (nd.cur + int(nd.cols.size()) - nd.pushed < nd.n) nd.cols.push_back(x);\n\
    \    }\n\n    int get_at(int d) {\n        auto &nd = nodes[d];\n        assert(nd.cur\
    \ < nd.n);\n        int cur = nd.cur++;\n        if (cur % 2 == 0) {\n       \
    \     if (int(nd.cols.size()) > nd.pushed) {\n                if (d + 1 < int(nodes.size()))\
    \ push_at(d + 1, nd.cols[nd.pushed]);\n                ++nd.pushed;\n        \
    \    }\n            assert(nd.pushed > 0);\n            int best = nd.cols[nd.state];\n\
    \            int b = (cur + 1 == nd.n ? nd.cols[nd.pushed - 1] : get_at(d + 1));\n\
    \            assert(nd.cols[nd.state] <= b);\n            while (nd.cols[nd.state]\
    \ < b)\n                if (select(nd.r0 + cur * nd.step, best, nd.cols[++nd.state]))\n\
    \                    best = nd.cols[nd.state];\n            return best;\n   \
    \     }\n        if (int(nd.cols.size()) > nd.pushed) {\n            if (d + 1\
    \ < int(nodes.size())) push_at(d + 1, nd.cols[nd.pushed]);\n            if (select(nd.r0\
    \ + cur * nd.step, nd.cols[nd.state], nd.cols[nd.pushed]))\n                nd.state\
    \ = nd.pushed;\n            ++nd.pushed;\n        }\n        assert(nd.pushed\
    \ > 0);\n        return nd.cols[nd.state];\n    }\n\n    // Standard 1D/1D DP:\
    \ call sequentially with i = r0, r0 + 1, ..., r0 + n - 1\n    int query(int i)\
    \ {\n        assert(!nodes.empty() && i == nodes[0].r0 + nodes[0].cur);\n    \
    \    push_at(0, nodes[0].cur);\n        return get_at(0);\n    }\n\n    // Manual\
    \ mode: push columns in strictly increasing order, then query rows\n    void push(int\
    \ col) {\n        assert(!nodes.empty());\n        push_at(0, col);\n    }\n \
    \   int get_argmin() {\n        assert(!nodes.empty());\n        return get_at(0);\n\
    \    }\n};\n"
  code: "#pragma once\n\n// source: https://noshi91.hatenablog.com/entry/2023/02/18/005856\n\
    \n// Online O(n) row-optima for lower-triangular totally monotone matrix.\n//\
    \ Supports both:\n// - f(r, c): value function, compared by comp (default std::less<>\
    \ -> leftmost min)\n// - select(r, u, v): for u < v, returns true iff v is strictly\
    \ better than u in row r\n// Default (r0 = 1): query(i) for i = 1..n returns leftmost\
    \ argopt in [0, i).\ntemplate<typename F, typename Compare = std::less<>>\nstruct\
    \ LARSCH {\n    struct Node {\n        int r0, step, n, cur = 0, pushed = 0, state\
    \ = 0;\n        std::vector<int> cols;\n        Node(int _r0, int _step, int _n)\
    \ : r0(_r0), step(_step), n(_n) {}\n    };\n    F f;\n    Compare comp;\n    std::vector<Node>\
    \ nodes;\n\n    LARSCH(int _n, F _f, Compare _comp = Compare(), int _r0 = 1)\n\
    \        : f(std::move(_f)), comp(std::move(_comp)) {\n        assert(_n >= 0);\n\
    \        for (int r0 = _r0, step = 1, rn = _n; rn > 0; rn /= 2) {\n          \
    \  nodes.emplace_back(r0, step, rn);\n            if (rn == 1) break;\n      \
    \      r0 += step, step *= 2;\n        }\n    }\n\n    bool select(int r, int\
    \ u, int v) {\n        if constexpr (std::invocable<F&, int, int, int>) return\
    \ f(r, u, v);\n        else return comp(f(r, v), f(r, u));\n    }\n\n    void\
    \ push_at(int d, int x) {\n        auto &nd = nodes[d];\n        while (int(nd.cols.size())\
    \ > nd.pushed &&\n               select(nd.r0 + (nd.cur + int(nd.cols.size())\
    \ - 1 - nd.pushed) * nd.step, nd.cols.back(), x))\n            nd.cols.pop_back();\n\
    \        if (nd.cur + int(nd.cols.size()) - nd.pushed < nd.n) nd.cols.push_back(x);\n\
    \    }\n\n    int get_at(int d) {\n        auto &nd = nodes[d];\n        assert(nd.cur\
    \ < nd.n);\n        int cur = nd.cur++;\n        if (cur % 2 == 0) {\n       \
    \     if (int(nd.cols.size()) > nd.pushed) {\n                if (d + 1 < int(nodes.size()))\
    \ push_at(d + 1, nd.cols[nd.pushed]);\n                ++nd.pushed;\n        \
    \    }\n            assert(nd.pushed > 0);\n            int best = nd.cols[nd.state];\n\
    \            int b = (cur + 1 == nd.n ? nd.cols[nd.pushed - 1] : get_at(d + 1));\n\
    \            assert(nd.cols[nd.state] <= b);\n            while (nd.cols[nd.state]\
    \ < b)\n                if (select(nd.r0 + cur * nd.step, best, nd.cols[++nd.state]))\n\
    \                    best = nd.cols[nd.state];\n            return best;\n   \
    \     }\n        if (int(nd.cols.size()) > nd.pushed) {\n            if (d + 1\
    \ < int(nodes.size())) push_at(d + 1, nd.cols[nd.pushed]);\n            if (select(nd.r0\
    \ + cur * nd.step, nd.cols[nd.state], nd.cols[nd.pushed]))\n                nd.state\
    \ = nd.pushed;\n            ++nd.pushed;\n        }\n        assert(nd.pushed\
    \ > 0);\n        return nd.cols[nd.state];\n    }\n\n    // Standard 1D/1D DP:\
    \ call sequentially with i = r0, r0 + 1, ..., r0 + n - 1\n    int query(int i)\
    \ {\n        assert(!nodes.empty() && i == nodes[0].r0 + nodes[0].cur);\n    \
    \    push_at(0, nodes[0].cur);\n        return get_at(0);\n    }\n\n    // Manual\
    \ mode: push columns in strictly increasing order, then query rows\n    void push(int\
    \ col) {\n        assert(!nodes.empty());\n        push_at(0, col);\n    }\n \
    \   int get_argmin() {\n        assert(!nodes.empty());\n        return get_at(0);\n\
    \    }\n};\n"
  dependsOn: []
  isVerificationFile: false
  path: Sequence/LARSCH.hpp
  requiredBy:
  - Sequence/monge_k_link_shortest_path.hpp
  timestamp: '2026-12-01 19:50:27+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/0_custom/monge_k_link_shortest_path.test.cpp
  - test/0_custom/LARSCH.test.cpp
documentation_of: Sequence/LARSCH.hpp
layout: document
title: LARSCH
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
