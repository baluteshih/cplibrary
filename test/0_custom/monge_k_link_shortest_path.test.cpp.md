---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Sequence/LARSCH.hpp
    title: LARSCH
  - icon: ':heavy_check_mark:'
    path: Sequence/SMAWK.hpp
    title: SMAWK
  - icon: ':heavy_check_mark:'
    path: Sequence/monge_k_link_shortest_path.hpp
    title: Fixed-Link Shortest Path in Monge Graphs
  - icon: ':question:'
    path: assumption.hpp
    title: assumption.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/aplusb
    links:
    - https://judge.yosupo.jp/problem/aplusb
  bundledCode: "#line 1 \"test/0_custom/monge_k_link_shortest_path.test.cpp\"\n#define\
    \ PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\n#line 2 \"assumption.hpp\"\
    \n\n#include <cassert>\n#include <bits/stdc++.h>\n#line 3 \"test/0_custom/monge_k_link_shortest_path.test.cpp\"\
    \n\n#line 2 \"Sequence/monge_k_link_shortest_path.hpp\"\n\n// source: Chi & Lian\
    \ (2026), \"A deterministic O(n log n) algorithm for fixed-link shortest paths\
    \ in concave Monge graphs\" (Theorem 1.2)\n\n#line 2 \"Sequence/SMAWK.hpp\"\n\n\
    // Supports both:\n// - f(r, c): value function, compared by comp (default std::less<>\
    \ -> leftmost min)\n// - select(r, u, v): for u < v, returns true iff v is strictly\
    \ better than u in row r\n// Required: for all r0 < r1, u < v: select(r0, u, v)\
    \ => select(r1, u, v)\ntemplate<typename F, typename Compare = std::less<>>\n\
    std::vector<int> SMAWK(int n, int m, F &&f, Compare comp = Compare()) {\n    assert(n\
    \ >= 0 && m >= 0);\n    if (n == 0) return {};\n    assert(m > 0);\n    auto select\
    \ = [&](int r, int u, int v) -> bool {\n        if constexpr (std::invocable<F&,\
    \ int, int, int>) return f(r, u, v);\n        else return comp(f(r, v), f(r, u));\n\
    \    };\n    auto solve = [&](auto &&self, int r0, int step, int rn, const std::vector<int>\
    \ &c) -> std::vector<int> {\n        std::vector<int> c2;\n        c2.reserve(std::min<int>(rn,\
    \ c.size()));\n        for (int i : c) {\n            while (!c2.empty() && select(r0\
    \ + int(c2.size() - 1) * step, c2.back(), i)) c2.pop_back();\n            if (int(c2.size())\
    \ < rn) c2.push_back(i);\n        }\n        if (rn == 1) return {c2[0]};\n  \
    \      auto a2 = self(self, r0 + step, step * 2, rn / 2, c2);\n        std::vector<int>\
    \ ans(rn);\n        for (int i = 0; i < int(a2.size()); ++i) ans[i * 2 + 1] =\
    \ a2[i];\n        for (int i = 0, j = 0; i < rn; i += 2) {\n            ans[i]\
    \ = c2[j];\n            const int end = i + 1 == rn ? c2.back() : ans[i + 1];\n\
    \            assert(c2[j] <= end);\n            while (c2[j] < end)\n        \
    \        if (select(r0 + i * step, ans[i], c2[++j])) ans[i] = c2[j];\n       \
    \ }\n        return ans;\n    };\n    std::vector<int> col(m);\n    std::iota(col.begin(),\
    \ col.end(), 0);\n    return solve(solve, 0, 1, n, col);\n}\n#line 2 \"Sequence/LARSCH.hpp\"\
    \n\n// source: https://noshi91.hatenablog.com/entry/2023/02/18/005856\n\n// Online\
    \ O(n) row-optima for lower-triangular totally monotone matrix.\n// Supports both:\n\
    // - f(r, c): value function, compared by comp (default std::less<> -> leftmost\
    \ min)\n// - select(r, u, v): for u < v, returns true iff v is strictly better\
    \ than u in row r\n// Default (r0 = 1): query(i) for i = 1..n returns leftmost\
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
    \    }\n};\n#line 7 \"Sequence/monge_k_link_shortest_path.hpp\"\n\n// Lemma 3.4:\
    \ Given shortest paths a (p edges) and b (q edges) with the same endpoints in\
    \ G_c,\n// constructs a shortest path in G_c with exactly r edges (p <= r <= q)\
    \ in O(q) time.\ninline std::vector<int> monge_path_exchange(const std::vector<int>\
    \ &a, const std::vector<int> &b, int r) {\n    int p = int(a.size()) - 1, q =\
    \ int(b.size()) - 1;\n    assert(p <= r && r <= q);\n    if (r == p) return a;\n\
    \    if (r == q) return b;\n    for (int j = 0, i = 0, target = r - p; j < q;\
    \ ++j) {\n        while (i < p && a[i + 1] <= b[j]) ++i;\n        if (j - i ==\
    \ target && b[j + 1] < a[i + 1]) {\n            std::vector<int> res;\n      \
    \      res.reserve(r + 1);\n            res.insert(res.end(), b.begin(), b.begin()\
    \ + j + 1);\n            res.insert(res.end(), a.begin() + i + 1, a.end());\n\
    \            return res;\n        }\n    }\n    assert(false);\n    return {};\n\
    }\n\n// Theorem 1.2: O(n log(min(k - 1, n - k) + 2)) time, O(n) space.\n// w(i,\
    \ j) (0 <= i < j <= n, |w| <= W): concave Monge if minimize=true, convex Monge\
    \ if minimize=false.\ntemplate<\n    bool minimize = true,\n    typename SumT\
    \ = void,  // 2 * n * W (defaults to decltype(w(0, 1)))\n    typename CalcT =\
    \ void, // 3 * n^2 * W (defaults to SumT)\n    typename WFn\n>\nauto monge_k_link_shortest_path(int\
    \ n, int k, WFn &&w) {\n    using RawT = std::decay_t<std::invoke_result_t<WFn&,\
    \ int, int>>;\n    using ST = std::conditional_t<std::is_void_v<SumT>, RawT, SumT>;\n\
    \    using CT = std::conditional_t<std::is_void_v<CalcT>, ST, CalcT>;\n    assert(n\
    \ >= 1 && 1 <= k && k <= n);\n\n    auto weight = [&](int a, int b) -> ST { return\
    \ minimize ? ST(w(a, b)) : -ST(w(a, b)); };\n    auto path_weight = [&](const\
    \ std::vector<int> &p) -> ST {\n        ST s = ST(0);\n        for (int i = 0;\
    \ i + 1 < int(p.size()); ++i) s += weight(p[i], p[i + 1]);\n        return s;\n\
    \    };\n    auto finish = [&](ST cost, std::vector<int> p) -> std::pair<ST, std::vector<int>>\
    \ {\n        return {minimize ? cost : -cost, std::move(p)};\n    };\n\n    if\
    \ (k == 1) return finish(weight(0, n), {0, n});\n    if (k == n) {\n        std::vector<int>\
    \ all(n + 1);\n        std::iota(all.begin(), all.end(), 0);\n        ST total\
    \ = path_weight(all);\n        return finish(total, std::move(all));\n    }\n\n\
    \    auto extreme_path = [&](int u, int t, ST charge, auto cmp) -> std::vector<int>\
    \ {\n        int m = t - u;\n        std::vector<CT> dp(m + 1, CT(0));\n     \
    \   std::vector<int> pre(m + 1, -1), path;\n        LARSCH solver(m, [&](int i,\
    \ int j) -> CT {\n            return dp[j] + CT(weight(u + j, u + i)) + CT(charge);\n\
    \        }, cmp);\n        for (int i = 1; i <= m; ++i) {\n            int j =\
    \ solver.query(i);\n            pre[i] = j;\n            dp[i] = dp[j] + CT(weight(u\
    \ + j, u + i)) + CT(charge);\n        }\n        for (int x = m; x != -1; x =\
    \ pre[x]) path.push_back(u + x);\n        std::reverse(path.begin(), path.end());\n\
    \        return path;\n    };\n\n    auto one_edge_update = [&](const std::vector<int>\
    \ &path, int delta) -> std::pair<ST, std::vector<int>> {\n        int r = int(path.size())\
    \ - 1, u = path[0], t = path[r], nr = r + delta;\n        assert(1 <= nr && nr\
    \ <= t - u);\n        std::vector<std::vector<int>> lv(nr + 1), lp(nr + 1);\n\
    \        lv[0] = {u};\n        std::vector<ST> cur_d = {ST(0)};\n        for (int\
    \ lay = 1; lay <= nr; ++lay) {\n            const auto &X = lv[lay - 1];\n   \
    \         int yl = (lay == nr ? t : delta == 1 ? std::max(path[lay - 1], u + 1)\
    \ : path[lay]);\n            int yr = (lay == nr ? t : delta == 1 ? std::min(path[lay],\
    \ t - 1) : path[lay + 1]);\n            int xn = int(X.size()), y_off = 0;\n \
    \           auto &V = lv[lay], &P = lp[lay];\n            std::vector<ST> nd;\n\
    \            V.reserve(yr - yl + 1), P.reserve(yr - yl + 1), nd.reserve(yr - yl\
    \ + 1);\n            if (X.back() == yl) {\n                if (xn >= 2) {\n \
    \                   int bc = 0;\n                    ST bv = cur_d[0] + weight(X[0],\
    \ yl);\n                    for (int col = 1; col < xn - 1; ++col)\n         \
    \               if (ST v = cur_d[col] + weight(X[col], yl); v < bv) bv = v, bc\
    \ = col;\n                    V.push_back(yl), P.push_back(bc), nd.push_back(bv);\n\
    \                }\n                y_off = 1;\n            }\n            if\
    \ (int rem = yr - yl + 1 - y_off; rem > 0) {\n                auto arg = SMAWK(rem,\
    \ xn, [&](int row, int col) -> ST {\n                    return cur_d[col] + weight(X[col],\
    \ yl + y_off + row);\n                });\n                for (int row = 0; row\
    \ < rem; ++row) {\n                    int y = yl + y_off + row, col = arg[row];\n\
    \                    V.push_back(y), P.push_back(col), nd.push_back(cur_d[col]\
    \ + weight(X[col], y));\n                }\n            }\n            cur_d.swap(nd);\n\
    \        }\n        std::vector<int> res(nr + 1);\n        for (int lay = nr,\
    \ idx = 0; lay >= 0; --lay) {\n            res[lay] = lv[lay][idx];\n        \
    \    if (lay > 0) idx = lp[lay][idx];\n        }\n        return {cur_d[0], std::move(res)};\n\
    \    };\n\n    auto adjust = [&](const std::vector<int> &bounds, std::vector<std::vector<int>>\
    \ &ps,\n                      int delta, int steps) -> std::pair<ST, ST> {\n \
    \       int b = int(bounds.size()) - 1;\n        std::vector<std::vector<int>>\
    \ cand_p(b);\n        std::vector<ST> cur_w(b), cand_w(b);\n        using Entry\
    \ = std::pair<ST, int>;\n        std::priority_queue<Entry, std::vector<Entry>,\
    \ std::greater<Entry>> pq;\n        auto enqueue = [&](int id) {\n           \
    \ int len = bounds[id + 1] - bounds[id], r = int(ps[id].size()) - 1;\n       \
    \     if ((delta == 1 && r < len) || (delta == -1 && r > 1)) {\n             \
    \   auto [nw, np] = one_edge_update(ps[id], delta);\n                cand_w[id]\
    \ = nw, cand_p[id] = std::move(np);\n                pq.emplace(nw - cur_w[id],\
    \ id);\n            }\n        };\n        for (int id = 0; id < b; ++id) cur_w[id]\
    \ = path_weight(ps[id]), enqueue(id);\n        ST last_diff = ST(0);\n       \
    \ for (int step = 0; step < steps; ++step) {\n            auto [diff, id] = pq.top();\n\
    \            pq.pop();\n            ps[id].swap(cand_p[id]), cur_w[id] = cand_w[id],\
    \ last_diff = diff;\n            if (step + 1 < steps) enqueue(id);\n        }\n\
    \        return {delta == 1 ? -last_diff : last_diff, cur_w[0]};\n    };\n\n \
    \   int B = std::min(k, n - k + 1);\n    std::vector<int> bounds(B + 1);\n   \
    \ for (int i = 0; i <= B; ++i) bounds[i] = int(1LL * i * n / B);\n    bool c_is_inf\
    \ = (B == k);\n    ST charge = ST(0);\n    if (!c_is_inf) {\n        std::vector<std::vector<int>>\
    \ init_p(B);\n        for (int id = 0; id < B; ++id) {\n            init_p[id].resize(bounds[id\
    \ + 1] - bounds[id] + 1);\n            std::iota(init_p[id].begin(), init_p[id].end(),\
    \ bounds[id]);\n        }\n        charge = adjust(bounds, init_p, -1, B - 1).first;\n\
    \    }\n\n    while (int(bounds.size()) - 1 > 1) {\n        std::vector<int> nb;\n\
    \        for (int i = 0; i < int(bounds.size()) - 1; i += 2) nb.push_back(bounds[i]);\n\
    \        nb.push_back(n);\n        bounds.swap(nb);\n\n        int b = int(bounds.size())\
    \ - 1, L = 0, U = 0;\n        std::vector<std::vector<int>> p_min(b), p_max(b);\n\
    \        if (c_is_inf) {\n            for (int id = 0; id < b; ++id) p_max[id]\
    \ = {bounds[id], bounds[id + 1]};\n            L = U = b, c_is_inf = false;\n\
    \        } else {\n            for (int id = 0; id < b; ++id) {\n            \
    \    p_min[id] = extreme_path(bounds[id], bounds[id + 1], charge, std::less<>());\n\
    \                p_max[id] = extreme_path(bounds[id], bounds[id + 1], charge,\
    \ std::less_equal<>());\n                L += int(p_min[id].size()) - 1, U +=\
    \ int(p_max[id].size()) - 1;\n            }\n        }\n        if (L <= k &&\
    \ k <= U) {\n            if (b == 1) {\n                auto ans_p = monge_path_exchange(p_min[0],\
    \ p_max[0], k);\n                ST total = path_weight(ans_p);\n            \
    \    return finish(total, std::move(ans_p));\n            }\n        } else {\n\
    \            bool add = (U < k);\n            auto &ps = add ? p_max : p_min;\n\
    \            auto [nc, w0] = adjust(bounds, ps, add ? 1 : -1, add ? k - U : L\
    \ - k);\n            charge = nc;\n            if (b == 1) return finish(w0, std::move(ps[0]));\n\
    \        }\n    }\n    assert(false);\n    return finish(ST(0), {});\n}\n#line\
    \ 5 \"test/0_custom/monge_k_link_shortest_path.test.cpp\"\n\nvoid test() {\n \
    \   std::mt19937_64 rng(880301);\n\n    // 1. Paper Example (Table 2, Section\
    \ 3.3):\n    //    k = 4, w(i, j) = (x[j] - x[i])^2, x = {0, 1, 2, 9, 10, 11,\
    \ 12, 13, 14}\n    {\n        std::vector<long long> x = {0, 1, 2, 9, 10, 11,\
    \ 12, 13, 14};\n        auto w = [&](int i, int j) {\n            long long d\
    \ = x[j] - x[i];\n            return d * d;\n        };\n        auto [cost, path]\
    \ = monge_k_link_shortest_path(8, 4, w);\n        assert(cost == 66);\n      \
    \  assert(int(path.size()) == 5 && path.front() == 0 && path.back() == 8);\n \
    \       long long check = 0;\n        for (int i = 0; i < 4; ++i) {\n        \
    \    assert(path[i] < path[i + 1]);\n            check += w(path[i], path[i +\
    \ 1]);\n        }\n        assert(check == cost);\n    }\n\n    // 2. Exhaustive\
    \ small n & all k in [1, n]:\n    //    Compare against O(n^2 k) brute-force DP\
    \ across:\n    //    - random concave Monge graphs (with heavy ties / collinearity)\n\
    \    //    - degenerate all-zero / linear / constant-slope graphs (maximum collinearity)\n\
    \    //    - both minimize = true and minimize = false\n    for (int n : {1, 2,\
    \ 3, 4, 5, 6, 7, 8, 9, 12, 16, 25}) {\n        for (int mode = 0; mode < 4; ++mode)\
    \ {\n            // Build concave Monge weight matrix W[i][j] (0 <= i < j <= n)\n\
    \            // Condition: W[a][c] + W[b][d] <= W[a][d] + W[b][c]\n          \
    \  // <=> cross-diff W[b][d] - W[b][c] - W[a][d] + W[a][c] <= 0\n            std::vector<std::vector<long\
    \ long>> W(n + 1, std::vector<long long>(n + 1, 0));\n            if (mode ==\
    \ 0) {\n                // Random concave Monge with moderate cross-diffs (some\
    \ zeros => ties)\n                for (int i = 0; i <= n; ++i) W[0][i] = int(rng()\
    \ % 21) - 10;\n                for (int i = 0; i <= n; ++i) W[i][0] = int(rng()\
    \ % 21) - 10;\n                for (int i = 1; i <= n; ++i)\n                \
    \    for (int j = 1; j <= n; ++j)\n                        W[i][j] = W[i][j -\
    \ 1] + W[i - 1][j] - W[i - 1][j - 1] - int(rng() % 4);\n            } else if\
    \ (mode == 1) {\n                // Heavy ties: cross-diffs mostly 0 or -1\n \
    \               for (int i = 1; i <= n; ++i)\n                    for (int j =\
    \ 1; j <= n; ++j)\n                        W[i][j] = W[i][j - 1] + W[i - 1][j]\
    \ - W[i - 1][j - 1] - int(rng() % 2);\n            } else if (mode == 2) {\n \
    \               // All-zero / affine weights (every path of length k has identical\
    \ cost!)\n                std::vector<long long> a(n + 1), b(n + 1);\n       \
    \         for (int i = 0; i <= n; ++i) a[i] = int(rng() % 11) - 5, b[i] = int(rng()\
    \ % 11) - 5;\n                for (int i = 0; i <= n; ++i)\n                 \
    \   for (int j = i + 1; j <= n; ++j)\n                        W[i][j] = a[i] +\
    \ b[j];\n            } else {\n                // 1D k-medians cost on sorted\
    \ array with duplicates\n                std::vector<long long> x(n), pref(n +\
    \ 1, 0);\n                for (int i = 0; i < n; ++i) x[i] = int(rng() % 7);\n\
    \                std::sort(x.begin(), x.end());\n                for (int i =\
    \ 0; i < n; ++i) pref[i + 1] = pref[i] + x[i];\n                for (int i = 0;\
    \ i < n; ++i)\n                    for (int j = i + 1; j <= n; ++j) {\n      \
    \                  int mid = (i + j) / 2;\n                        long long left\
    \ = x[mid] * (mid - i) - (pref[mid] - pref[i]);\n                        long\
    \ long right = (pref[j] - pref[mid]) - x[mid] * (j - mid);\n                 \
    \       W[i][j] = left + right;\n                    }\n            }\n\n    \
    \        // Brute-force O(n^2 * n) DP for all k = 1..n\n            constexpr\
    \ long long INF = (1LL << 60);\n            std::vector<std::vector<long long>>\
    \ dp(n + 1, std::vector<long long>(n + 1, INF));\n            dp[0][0] = 0;\n\
    \            for (int kk = 1; kk <= n; ++kk)\n                for (int i = kk;\
    \ i <= n; ++i)\n                    for (int j = kk - 1; j < i; ++j)\n       \
    \                 dp[kk][i] = std::min(dp[kk][i], dp[kk - 1][j] + W[j][i]);\n\n\
    \            for (int k = 1; k <= n; ++k) {\n                auto [cost, path]\
    \ = monge_k_link_shortest_path(n, k, [&](int i, int j) {\n                   \
    \ assert(0 <= i && i < j && j <= n);\n                    return W[i][j];\n  \
    \              });\n                assert(cost == dp[k][n]);\n              \
    \  assert(int(path.size()) == k + 1 && path.front() == 0 && path.back() == n);\n\
    \                long long sum = 0;\n                for (int i = 0; i < k; ++i)\
    \ {\n                    assert(path[i] < path[i + 1]);\n                    sum\
    \ += W[path[i]][path[i + 1]];\n                }\n                assert(sum ==\
    \ cost);\n\n                // Also test minimize = false on negated W with explicit\
    \ SumT / CalcT\n                auto [max_cost, max_path] = monge_k_link_shortest_path<false,\
    \ long long, __int128>(\n                    n, k, [&](int i, int j) { return\
    \ -W[i][j]; }\n                );\n                assert(max_cost == -dp[k][n]);\n\
    \                assert(int(max_path.size()) == k + 1 && max_path.front() == 0\
    \ && max_path.back() == n);\n                long long max_sum = 0;\n        \
    \        for (int i = 0; i < k; ++i) {\n                    assert(max_path[i]\
    \ < max_path[i + 1]);\n                    max_sum += -W[max_path[i]][max_path[i\
    \ + 1]];\n                }\n                assert(max_sum == max_cost);\n  \
    \          }\n        }\n    }\n\n    // 3. Large-weight stress test (|w(i, j)|\
    \ up to ~1e12, needs __int128 CalcT)\n    {\n        int n = 60;\n        std::vector<long\
    \ long> x(n + 1, 0);\n        for (int i = 1; i <= n; ++i) x[i] = x[i - 1] + int(rng()\
    \ % 100000);\n        auto w = [&](int i, int j) -> long long {\n            long\
    \ long d = x[j] - x[i];\n            return d * d;\n        };\n        constexpr\
    \ long long INF = (1LL << 62);\n        std::vector<std::vector<long long>> dp(n\
    \ + 1, std::vector<long long>(n + 1, INF));\n        dp[0][0] = 0;\n        for\
    \ (int kk = 1; kk <= n; ++kk)\n            for (int i = kk; i <= n; ++i)\n   \
    \             for (int j = kk - 1; j < i; ++j)\n                    dp[kk][i]\
    \ = std::min(dp[kk][i], dp[kk - 1][j] + w(j, i));\n\n        for (int k : {1,\
    \ 2, 3, 10, 29, 30, 31, 50, 58, 59, 60}) {\n            auto [cost, path] = monge_k_link_shortest_path<true,\
    \ long long, __int128>(n, k, w);\n            assert(cost == dp[k][n]);\n    \
    \        assert(int(path.size()) == k + 1 && path.front() == 0 && path.back()\
    \ == n);\n            long long sum = 0;\n            for (int i = 0; i < k; ++i)\
    \ {\n                assert(path[i] < path[i + 1]);\n                sum += w(path[i],\
    \ path[i + 1]);\n            }\n            assert(sum == cost);\n        }\n\
    \    }\n}\n\nint main() {\n    test();\n    int a, b;\n    std::cin >> a >> b;\n\
    \    std::cout << a + b << \"\\n\";\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\n#include \"assumption.hpp\"\
    \n\n#include \"Sequence/monge_k_link_shortest_path.hpp\"\n\nvoid test() {\n  \
    \  std::mt19937_64 rng(880301);\n\n    // 1. Paper Example (Table 2, Section 3.3):\n\
    \    //    k = 4, w(i, j) = (x[j] - x[i])^2, x = {0, 1, 2, 9, 10, 11, 12, 13,\
    \ 14}\n    {\n        std::vector<long long> x = {0, 1, 2, 9, 10, 11, 12, 13,\
    \ 14};\n        auto w = [&](int i, int j) {\n            long long d = x[j] -\
    \ x[i];\n            return d * d;\n        };\n        auto [cost, path] = monge_k_link_shortest_path(8,\
    \ 4, w);\n        assert(cost == 66);\n        assert(int(path.size()) == 5 &&\
    \ path.front() == 0 && path.back() == 8);\n        long long check = 0;\n    \
    \    for (int i = 0; i < 4; ++i) {\n            assert(path[i] < path[i + 1]);\n\
    \            check += w(path[i], path[i + 1]);\n        }\n        assert(check\
    \ == cost);\n    }\n\n    // 2. Exhaustive small n & all k in [1, n]:\n    //\
    \    Compare against O(n^2 k) brute-force DP across:\n    //    - random concave\
    \ Monge graphs (with heavy ties / collinearity)\n    //    - degenerate all-zero\
    \ / linear / constant-slope graphs (maximum collinearity)\n    //    - both minimize\
    \ = true and minimize = false\n    for (int n : {1, 2, 3, 4, 5, 6, 7, 8, 9, 12,\
    \ 16, 25}) {\n        for (int mode = 0; mode < 4; ++mode) {\n            // Build\
    \ concave Monge weight matrix W[i][j] (0 <= i < j <= n)\n            // Condition:\
    \ W[a][c] + W[b][d] <= W[a][d] + W[b][c]\n            // <=> cross-diff W[b][d]\
    \ - W[b][c] - W[a][d] + W[a][c] <= 0\n            std::vector<std::vector<long\
    \ long>> W(n + 1, std::vector<long long>(n + 1, 0));\n            if (mode ==\
    \ 0) {\n                // Random concave Monge with moderate cross-diffs (some\
    \ zeros => ties)\n                for (int i = 0; i <= n; ++i) W[0][i] = int(rng()\
    \ % 21) - 10;\n                for (int i = 0; i <= n; ++i) W[i][0] = int(rng()\
    \ % 21) - 10;\n                for (int i = 1; i <= n; ++i)\n                \
    \    for (int j = 1; j <= n; ++j)\n                        W[i][j] = W[i][j -\
    \ 1] + W[i - 1][j] - W[i - 1][j - 1] - int(rng() % 4);\n            } else if\
    \ (mode == 1) {\n                // Heavy ties: cross-diffs mostly 0 or -1\n \
    \               for (int i = 1; i <= n; ++i)\n                    for (int j =\
    \ 1; j <= n; ++j)\n                        W[i][j] = W[i][j - 1] + W[i - 1][j]\
    \ - W[i - 1][j - 1] - int(rng() % 2);\n            } else if (mode == 2) {\n \
    \               // All-zero / affine weights (every path of length k has identical\
    \ cost!)\n                std::vector<long long> a(n + 1), b(n + 1);\n       \
    \         for (int i = 0; i <= n; ++i) a[i] = int(rng() % 11) - 5, b[i] = int(rng()\
    \ % 11) - 5;\n                for (int i = 0; i <= n; ++i)\n                 \
    \   for (int j = i + 1; j <= n; ++j)\n                        W[i][j] = a[i] +\
    \ b[j];\n            } else {\n                // 1D k-medians cost on sorted\
    \ array with duplicates\n                std::vector<long long> x(n), pref(n +\
    \ 1, 0);\n                for (int i = 0; i < n; ++i) x[i] = int(rng() % 7);\n\
    \                std::sort(x.begin(), x.end());\n                for (int i =\
    \ 0; i < n; ++i) pref[i + 1] = pref[i] + x[i];\n                for (int i = 0;\
    \ i < n; ++i)\n                    for (int j = i + 1; j <= n; ++j) {\n      \
    \                  int mid = (i + j) / 2;\n                        long long left\
    \ = x[mid] * (mid - i) - (pref[mid] - pref[i]);\n                        long\
    \ long right = (pref[j] - pref[mid]) - x[mid] * (j - mid);\n                 \
    \       W[i][j] = left + right;\n                    }\n            }\n\n    \
    \        // Brute-force O(n^2 * n) DP for all k = 1..n\n            constexpr\
    \ long long INF = (1LL << 60);\n            std::vector<std::vector<long long>>\
    \ dp(n + 1, std::vector<long long>(n + 1, INF));\n            dp[0][0] = 0;\n\
    \            for (int kk = 1; kk <= n; ++kk)\n                for (int i = kk;\
    \ i <= n; ++i)\n                    for (int j = kk - 1; j < i; ++j)\n       \
    \                 dp[kk][i] = std::min(dp[kk][i], dp[kk - 1][j] + W[j][i]);\n\n\
    \            for (int k = 1; k <= n; ++k) {\n                auto [cost, path]\
    \ = monge_k_link_shortest_path(n, k, [&](int i, int j) {\n                   \
    \ assert(0 <= i && i < j && j <= n);\n                    return W[i][j];\n  \
    \              });\n                assert(cost == dp[k][n]);\n              \
    \  assert(int(path.size()) == k + 1 && path.front() == 0 && path.back() == n);\n\
    \                long long sum = 0;\n                for (int i = 0; i < k; ++i)\
    \ {\n                    assert(path[i] < path[i + 1]);\n                    sum\
    \ += W[path[i]][path[i + 1]];\n                }\n                assert(sum ==\
    \ cost);\n\n                // Also test minimize = false on negated W with explicit\
    \ SumT / CalcT\n                auto [max_cost, max_path] = monge_k_link_shortest_path<false,\
    \ long long, __int128>(\n                    n, k, [&](int i, int j) { return\
    \ -W[i][j]; }\n                );\n                assert(max_cost == -dp[k][n]);\n\
    \                assert(int(max_path.size()) == k + 1 && max_path.front() == 0\
    \ && max_path.back() == n);\n                long long max_sum = 0;\n        \
    \        for (int i = 0; i < k; ++i) {\n                    assert(max_path[i]\
    \ < max_path[i + 1]);\n                    max_sum += -W[max_path[i]][max_path[i\
    \ + 1]];\n                }\n                assert(max_sum == max_cost);\n  \
    \          }\n        }\n    }\n\n    // 3. Large-weight stress test (|w(i, j)|\
    \ up to ~1e12, needs __int128 CalcT)\n    {\n        int n = 60;\n        std::vector<long\
    \ long> x(n + 1, 0);\n        for (int i = 1; i <= n; ++i) x[i] = x[i - 1] + int(rng()\
    \ % 100000);\n        auto w = [&](int i, int j) -> long long {\n            long\
    \ long d = x[j] - x[i];\n            return d * d;\n        };\n        constexpr\
    \ long long INF = (1LL << 62);\n        std::vector<std::vector<long long>> dp(n\
    \ + 1, std::vector<long long>(n + 1, INF));\n        dp[0][0] = 0;\n        for\
    \ (int kk = 1; kk <= n; ++kk)\n            for (int i = kk; i <= n; ++i)\n   \
    \             for (int j = kk - 1; j < i; ++j)\n                    dp[kk][i]\
    \ = std::min(dp[kk][i], dp[kk - 1][j] + w(j, i));\n\n        for (int k : {1,\
    \ 2, 3, 10, 29, 30, 31, 50, 58, 59, 60}) {\n            auto [cost, path] = monge_k_link_shortest_path<true,\
    \ long long, __int128>(n, k, w);\n            assert(cost == dp[k][n]);\n    \
    \        assert(int(path.size()) == k + 1 && path.front() == 0 && path.back()\
    \ == n);\n            long long sum = 0;\n            for (int i = 0; i < k; ++i)\
    \ {\n                assert(path[i] < path[i + 1]);\n                sum += w(path[i],\
    \ path[i + 1]);\n            }\n            assert(sum == cost);\n        }\n\
    \    }\n}\n\nint main() {\n    test();\n    int a, b;\n    std::cin >> a >> b;\n\
    \    std::cout << a + b << \"\\n\";\n}\n"
  dependsOn:
  - assumption.hpp
  - Sequence/monge_k_link_shortest_path.hpp
  - Sequence/SMAWK.hpp
  - Sequence/LARSCH.hpp
  isVerificationFile: true
  path: test/0_custom/monge_k_link_shortest_path.test.cpp
  requiredBy: []
  timestamp: '2026-12-01 20:40:18+08:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/0_custom/monge_k_link_shortest_path.test.cpp
layout: document
redirect_from:
- /verify/test/0_custom/monge_k_link_shortest_path.test.cpp
- /verify/test/0_custom/monge_k_link_shortest_path.test.cpp.html
title: test/0_custom/monge_k_link_shortest_path.test.cpp
---
