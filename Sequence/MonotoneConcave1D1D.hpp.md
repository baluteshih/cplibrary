---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Sequence/monotone_split.hpp
    title: Sequence/monotone_split.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/0_custom/MonotoneConcave1D1D.test.cpp
    title: test/0_custom/MonotoneConcave1D1D.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Sequence/MonotoneConcave1D1D.hpp\"\n\n#line 2 \"Sequence/monotone_split.hpp\"\
    \n\n// Given u < v and half-open [l, r) (l < r), finds the smallest x in [l, r)\n\
    // where the takeover occurs, or returns r if none.\n// - QueueMode = true  (Convex\
    \ Min / Concave Max): takeover = v is strictly better than u\n// - QueueMode =\
    \ false (Concave Min / Convex Max): takeover = u is better than or equal to v\n\
    template<bool QueueMode, typename F, typename Compare = std::less<>>\nint monotone_split(F\
    \ &f, Compare &comp, int u, int v, int l, int r) {\n    assert(l < r);\n    if\
    \ constexpr (std::invocable<F&, int, int, int, int>) {\n        int res = f(u,\
    \ v, l, r);\n        assert(l <= res && res <= r);\n        return res;\n    }\
    \ else {\n        auto cond = [&](int x) -> bool {\n            bool v_better;\n\
    \            if constexpr (std::invocable<F&, int, int, int>) v_better = f(x,\
    \ u, v);\n            else v_better = comp(f(x, v), f(x, u));\n            return\
    \ QueueMode ? v_better : !v_better;\n        };\n        if (cond(l)) return l;\n\
    \        if (l + 1 == r || !cond(r - 1)) return r;\n        int lo = l + 1, hi\
    \ = r - 1;\n        while (lo < hi) {\n            int mid = lo + (hi - lo) /\
    \ 2;\n            if (cond(mid)) hi = mid;\n            else lo = mid + 1;\n \
    \       }\n        return lo;\n    }\n}\n#line 4 \"Sequence/MonotoneConcave1D1D.hpp\"\
    \n\n// Online 1D/1D DP with non-increasing optimal decision (Concave Min / Convex\
    \ Max).\n// Supports:\n// - f(r, c): value function, compared by comp (default\
    \ std::less<> -> leftmost min)\n// - select(r, u, v): for u < v, returns true\
    \ iff v is strictly better than u in row r\n// - find_split(u, v, l, r): smallest\
    \ x in [l, r) where u is better than or equal to v, else r\ntemplate<typename\
    \ F, typename Compare = std::less<>>\nstruct MonotoneConcave1D1D {\n    int r0,\
    \ cur, r_end;\n    F f;\n    Compare comp;\n    std::vector<std::pair<int, int>>\
    \ stk; // {col, expire_row}, strictly decreasing expire_row\n\n    MonotoneConcave1D1D(int\
    \ _n, F _f, Compare _comp = Compare(), int _r0 = 1)\n        : r0(_r0), cur(_r0),\
    \ r_end(_r0 + _n), f(std::move(_f)), comp(std::move(_comp)) {\n        assert(_n\
    \ >= 0);\n    }\n\n    void push(int col) {\n        assert(cur < r_end);\n  \
    \      while (stk.size() >= 2 && stk.back().second <= cur) stk.pop_back();\n \
    \       int lo = cur;\n        while (!stk.empty()) {\n            int r = stk.back().second;\n\
    \            int t = monotone_split<false>(f, comp, stk.back().first, col, lo,\
    \ r);\n            if (t == cur) return;\n            if (t == r) lo = r, stk.pop_back();\n\
    \            else { stk.emplace_back(col, t); return; }\n        }\n        stk.emplace_back(col,\
    \ r_end);\n    }\n\n    int get_argmin() {\n        assert(cur < r_end);\n   \
    \     while (stk.size() >= 2 && stk.back().second <= cur) stk.pop_back();\n  \
    \      assert(!stk.empty());\n        ++cur;\n        return stk.back().first;\n\
    \    }\n\n    int query(int i) {\n        assert(i == cur && cur < r_end);\n \
    \       push(cur - r0);\n        return get_argmin();\n    }\n};\n"
  code: "#pragma once\n\n#include \"Sequence/monotone_split.hpp\"\n\n// Online 1D/1D\
    \ DP with non-increasing optimal decision (Concave Min / Convex Max).\n// Supports:\n\
    // - f(r, c): value function, compared by comp (default std::less<> -> leftmost\
    \ min)\n// - select(r, u, v): for u < v, returns true iff v is strictly better\
    \ than u in row r\n// - find_split(u, v, l, r): smallest x in [l, r) where u is\
    \ better than or equal to v, else r\ntemplate<typename F, typename Compare = std::less<>>\n\
    struct MonotoneConcave1D1D {\n    int r0, cur, r_end;\n    F f;\n    Compare comp;\n\
    \    std::vector<std::pair<int, int>> stk; // {col, expire_row}, strictly decreasing\
    \ expire_row\n\n    MonotoneConcave1D1D(int _n, F _f, Compare _comp = Compare(),\
    \ int _r0 = 1)\n        : r0(_r0), cur(_r0), r_end(_r0 + _n), f(std::move(_f)),\
    \ comp(std::move(_comp)) {\n        assert(_n >= 0);\n    }\n\n    void push(int\
    \ col) {\n        assert(cur < r_end);\n        while (stk.size() >= 2 && stk.back().second\
    \ <= cur) stk.pop_back();\n        int lo = cur;\n        while (!stk.empty())\
    \ {\n            int r = stk.back().second;\n            int t = monotone_split<false>(f,\
    \ comp, stk.back().first, col, lo, r);\n            if (t == cur) return;\n  \
    \          if (t == r) lo = r, stk.pop_back();\n            else { stk.emplace_back(col,\
    \ t); return; }\n        }\n        stk.emplace_back(col, r_end);\n    }\n\n \
    \   int get_argmin() {\n        assert(cur < r_end);\n        while (stk.size()\
    \ >= 2 && stk.back().second <= cur) stk.pop_back();\n        assert(!stk.empty());\n\
    \        ++cur;\n        return stk.back().first;\n    }\n\n    int query(int\
    \ i) {\n        assert(i == cur && cur < r_end);\n        push(cur - r0);\n  \
    \      return get_argmin();\n    }\n};\n"
  dependsOn:
  - Sequence/monotone_split.hpp
  isVerificationFile: false
  path: Sequence/MonotoneConcave1D1D.hpp
  requiredBy: []
  timestamp: '2026-12-01 19:50:27+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/0_custom/MonotoneConcave1D1D.test.cpp
documentation_of: Sequence/MonotoneConcave1D1D.hpp
layout: document
title: Monotone Concave 1D/1D DP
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
