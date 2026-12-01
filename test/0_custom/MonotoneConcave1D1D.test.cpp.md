---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Sequence/MonotoneConcave1D1D.hpp
    title: Monotone Concave 1D/1D DP
  - icon: ':heavy_check_mark:'
    path: Sequence/monotone_split.hpp
    title: Sequence/monotone_split.hpp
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
  bundledCode: "#line 1 \"test/0_custom/MonotoneConcave1D1D.test.cpp\"\n#define PROBLEM\
    \ \"https://judge.yosupo.jp/problem/aplusb\"\n#line 2 \"assumption.hpp\"\n\n#include\
    \ <cassert>\n#include <bits/stdc++.h>\n#line 3 \"test/0_custom/MonotoneConcave1D1D.test.cpp\"\
    \n\n#line 2 \"Sequence/MonotoneConcave1D1D.hpp\"\n\n#line 2 \"Sequence/monotone_split.hpp\"\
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
    \       push(cur - r0);\n        return get_argmin();\n    }\n};\n#line 5 \"test/0_custom/MonotoneConcave1D1D.test.cpp\"\
    \n\nstruct SimpleSeg {\n    int n;\n    std::vector<long long> mx;\n    SimpleSeg(const\
    \ std::vector<long long> &a) : n(a.size()), mx(4 * n) {\n        auto build =\
    \ [&](auto &&self, int rt, int l, int r) -> void {\n            if (r - l == 1)\
    \ { mx[rt] = a[l]; return; }\n            int mid = (l + r) >> 1;\n          \
    \  self(self, rt << 1, l, mid);\n            self(self, rt << 1 | 1, mid, r);\n\
    \            mx[rt] = std::max(mx[rt << 1], mx[rt << 1 | 1]);\n        };\n  \
    \      build(build, 1, 0, n);\n    }\n    int range_left_search(const auto &cond,\
    \ int L, int R) {\n        auto dfs = [&](auto &&self, int rt, int l, int r) ->\
    \ int {\n            if (r <= L || R <= l || !cond(mx[rt])) return R;\n      \
    \      if (r - l == 1) return l;\n            int mid = (l + r) >> 1;\n      \
    \      int res = self(self, rt << 1, l, mid);\n            return res == R ? self(self,\
    \ rt << 1 | 1, mid, r) : res;\n        };\n        return dfs(dfs, 1, 0, n);\n\
    \    }\n};\n\nstruct OnlyLess {\n    long long v;\n    bool operator<(const OnlyLess\
    \ &o) const { return v < o.v; }\n};\n\nvoid test() {\n    std::mt19937_64 rng(880301);\n\
    \n    // 1. Edge cases & OnlyLess\n    {\n        MonotoneConcave1D1D s0(0, [](int,\
    \ int) { return 0; });\n        (void)s0;\n        MonotoneConcave1D1D s1(1, [](int,\
    \ int) { return OnlyLess{0}; });\n        assert(s1.query(1) == 0);\n        MonotoneConcave1D1D\
    \ s1_r0(1, [](int, int) { return OnlyLess{0}; }, std::less<>(), 0);\n        assert(s1_r0.query(0)\
    \ == 0);\n    }\n\n    // 2. Random concave Monge (min) & convex Monge (max),\
    \ 2-arg, 3-arg, r0 = 0, r0 = k\n    for (int n : {1, 2, 3, 4, 5, 8, 15, 16, 33,\
    \ 80}) {\n        for (int tc = 0; tc < 10; ++tc) {\n            std::vector<std::vector<long\
    \ long>> W(n + 1, std::vector<long long>(n + 1, 0));\n            for (int i =\
    \ 0; i <= n; ++i) W[0][i] = int(rng() % 21) - 10;\n            for (int j = 0;\
    \ j <= n; ++j) W[j][0] = int(rng() % 21) - 10;\n            for (int j = 1; j\
    \ <= n; ++j)\n                for (int i = 1; i <= n; ++i) {\n               \
    \     long long d = int(rng() % 5); // cross-diff >= 0 => concave Monge\n    \
    \                W[j][i] = W[j][i - 1] + W[j - 1][i] - W[j - 1][i - 1] + d;\n\
    \                }\n\n            std::vector<long long> extra(n + 1);\n     \
    \       for (int i = 0; i <= n; ++i) extra[i] = int(rng() % 11) - 5;\n\n     \
    \       // 2a. 2-arg concave min DP\n            std::vector<long long> dp(n +\
    \ 1, 0), brute(n + 1, 0);\n            dp[0] = brute[0] = extra[0];\n        \
    \    MonotoneConcave1D1D solver_min(n, [&](int i, int j) {\n                assert(0\
    \ <= j && j < i && i <= n);\n                return dp[j] + W[j][i];\n       \
    \     });\n            for (int i = 1; i <= n; ++i) {\n                int got\
    \ = solver_min.query(i);\n                int best = 0;\n                for (int\
    \ j = 1; j < i; ++j)\n                    if (brute[j] + W[j][i] < brute[best]\
    \ + W[best][i]) best = j;\n                assert(got == best);\n            \
    \    dp[i] = dp[got] + W[got][i] + extra[i];\n                brute[i] = brute[best]\
    \ + W[best][i] + extra[i];\n            }\n\n            // 2b. 2-arg convex max\
    \ DP with std::greater<>()\n            std::fill(dp.begin(), dp.end(), 0);\n\
    \            std::fill(brute.begin(), brute.end(), 0);\n            dp[0] = brute[0]\
    \ = extra[0];\n            MonotoneConcave1D1D solver_max(n, [&](int i, int j)\
    \ {\n                assert(0 <= j && j < i && i <= n);\n                return\
    \ dp[j] - W[j][i];\n            }, std::greater<>());\n            for (int i\
    \ = 1; i <= n; ++i) {\n                int got = solver_max.query(i);\n      \
    \          int best = 0;\n                for (int j = 1; j < i; ++j)\n      \
    \              if (brute[j] - W[j][i] > brute[best] - W[best][i]) best = j;\n\
    \                assert(got == best);\n                dp[i] = dp[got] - W[got][i]\
    \ + extra[i];\n                brute[i] = brute[best] - W[best][i] + extra[i];\n\
    \            }\n\n            // 2c. 3-arg select with r0 = 0\n            MonotoneConcave1D1D\
    \ solver_sel(n, [&](int i, int u, int v) {\n                assert(0 <= u && u\
    \ < v && v <= i && i < n);\n                return W[v][i] < W[u][i];\n      \
    \      }, std::less<>(), 0);\n            for (int i = 0; i < n; ++i) {\n    \
    \            int got = solver_sel.query(i);\n                int best = 0;\n \
    \               for (int j = 1; j <= i; ++j)\n                    if (W[j][i]\
    \ < W[best][i]) best = j;\n                assert(got == best);\n            }\n\
    \n            // 2d. Delayed transition r0 = k\n            if (n >= 3) {\n  \
    \              int k = int(rng() % (n - 1)) + 2;\n                std::fill(dp.begin(),\
    \ dp.end(), 0);\n                std::fill(brute.begin(), brute.end(), 0);\n \
    \               for (int i = 0; i < k; ++i) dp[i] = brute[i] = extra[i];\n   \
    \             MonotoneConcave1D1D solver_del(n - k + 1, [&](int i, int j) {\n\
    \                    return dp[j] + W[j][i];\n                }, std::less<>(),\
    \ k);\n                for (int i = k; i <= n; ++i) {\n                    int\
    \ got = solver_del.query(i);\n                    int best = 0;\n            \
    \        for (int j = 1; j <= i - k; ++j)\n                        if (brute[j]\
    \ + W[j][i] < brute[best] + W[best][i]) best = j;\n                    assert(got\
    \ == best);\n                    dp[i] = dp[got] + W[got][i] + extra[i];\n   \
    \                 brute[i] = brute[best] + W[best][i] + extra[i];\n          \
    \      }\n            }\n        }\n    }\n\n    // 3. 4-arg find_split with SegmentTree::range_left_search\n\
    \    //    dp[i] = min_{0 <= j < i} (dp[j] + m[j] * A[i] + b[j]), where A[i] is\
    \ non-decreasing\n    //    and m[j] is strictly increasing => u <= v at x iff\
    \ (m[v] - m[u]) * A[x] >= (dp[u] + b[u]) - (dp[v] + b[v]).\n    for (int tc =\
    \ 0; tc < 50; ++tc) {\n        int n = int(rng() % 80) + 1;\n        std::vector<long\
    \ long> A(n + 1, 0), slope(n, 0), intercept(n, 0);\n        for (int i = 1; i\
    \ <= n; ++i) A[i] = A[i - 1] + int(rng() % 5);\n        slope[0] = int(rng() %\
    \ 5) + 1;\n        for (int j = 1; j < n; ++j) slope[j] = slope[j - 1] + int(rng()\
    \ % 5) + 1;\n        for (int j = 0; j < n; ++j) intercept[j] = int(rng() % 41)\
    \ - 20;\n\n        SimpleSeg seg(A);\n        std::vector<long long> dp(n + 1,\
    \ 0), brute(n + 1, 0);\n        auto eval = [&](int i, int j) { return dp[j] +\
    \ slope[j] * A[i] + intercept[j]; };\n\n        MonotoneConcave1D1D solver(n,\
    \ [&](int u, int v, int l, int r) {\n            long long num = (dp[u] + intercept[u])\
    \ - (dp[v] + intercept[v]);\n            long long den = slope[v] - slope[u];\
    \ // > 0\n            // Need den * A[x] >= num <=> A[x] >= ceil(num / den)\n\
    \            long long q = num >= 0 ? (num + den - 1) / den : -((-num) / den);\n\
    \            return seg.range_left_search([&](long long node_max) {\n        \
    \        return node_max >= q;\n            }, l, r);\n        });\n\n       \
    \ for (int i = 1; i <= n; ++i) {\n            int got = solver.query(i);\n   \
    \         int best = 0;\n            for (int j = 1; j < i; ++j)\n           \
    \     if (brute[j] + slope[j] * A[i] + intercept[j] < brute[best] + slope[best]\
    \ * A[i] + intercept[best])\n                    best = j;\n            assert(got\
    \ == best);\n            dp[i] = eval(i, got);\n            brute[i] = brute[best]\
    \ + slope[best] * A[i] + intercept[best];\n        }\n    }\n\n    // 4. Manual\
    \ push + get_argmin (multiple pushes / skipped rows)\n    for (int tc = 0; tc\
    \ < 30; ++tc) {\n        int n = int(rng() % 30) + 1;\n        int m = int(rng()\
    \ % 30) + 1;\n        std::vector<std::vector<long long>> M(n, std::vector<long\
    \ long>(m, 0));\n        for (int i = 0; i < n; ++i) M[i][0] = int(rng() % 11)\
    \ - 5;\n        for (int j = 0; j < m; ++j) M[0][j] = int(rng() % 11) - 5;\n \
    \       for (int i = 1; i < n; ++i)\n            for (int j = 1; j < m; ++j)\n\
    \                M[i][j] = M[i][j - 1] + M[i - 1][j] - M[i - 1][j - 1] + int(rng()\
    \ % 4);\n\n        MonotoneConcave1D1D solver(n, [&](int r, int c) { return M[r][c];\
    \ }, std::less<>(), 0);\n        std::vector<int> pushed;\n        int nxt = 0;\n\
    \        for (int r = 0; r < n; ++r) {\n            int cnt = (r == 0 ? 1 : int(rng()\
    \ % 3));\n            while (cnt-- && nxt < m) {\n                solver.push(nxt);\n\
    \                pushed.push_back(nxt);\n                ++nxt;\n            }\n\
    \            int got = solver.get_argmin();\n            int best = pushed[0];\n\
    \            for (int c : pushed)\n                if (M[r][c] < M[r][best]) best\
    \ = c;\n            assert(got == best);\n        }\n    }\n}\n\nint main() {\n\
    \    test();\n    int a, b;\n    std::cin >> a >> b;\n    std::cout << a + b <<\
    \ \"\\n\";\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\n#include \"assumption.hpp\"\
    \n\n#include \"Sequence/MonotoneConcave1D1D.hpp\"\n\nstruct SimpleSeg {\n    int\
    \ n;\n    std::vector<long long> mx;\n    SimpleSeg(const std::vector<long long>\
    \ &a) : n(a.size()), mx(4 * n) {\n        auto build = [&](auto &&self, int rt,\
    \ int l, int r) -> void {\n            if (r - l == 1) { mx[rt] = a[l]; return;\
    \ }\n            int mid = (l + r) >> 1;\n            self(self, rt << 1, l, mid);\n\
    \            self(self, rt << 1 | 1, mid, r);\n            mx[rt] = std::max(mx[rt\
    \ << 1], mx[rt << 1 | 1]);\n        };\n        build(build, 1, 0, n);\n    }\n\
    \    int range_left_search(const auto &cond, int L, int R) {\n        auto dfs\
    \ = [&](auto &&self, int rt, int l, int r) -> int {\n            if (r <= L ||\
    \ R <= l || !cond(mx[rt])) return R;\n            if (r - l == 1) return l;\n\
    \            int mid = (l + r) >> 1;\n            int res = self(self, rt << 1,\
    \ l, mid);\n            return res == R ? self(self, rt << 1 | 1, mid, r) : res;\n\
    \        };\n        return dfs(dfs, 1, 0, n);\n    }\n};\n\nstruct OnlyLess {\n\
    \    long long v;\n    bool operator<(const OnlyLess &o) const { return v < o.v;\
    \ }\n};\n\nvoid test() {\n    std::mt19937_64 rng(880301);\n\n    // 1. Edge cases\
    \ & OnlyLess\n    {\n        MonotoneConcave1D1D s0(0, [](int, int) { return 0;\
    \ });\n        (void)s0;\n        MonotoneConcave1D1D s1(1, [](int, int) { return\
    \ OnlyLess{0}; });\n        assert(s1.query(1) == 0);\n        MonotoneConcave1D1D\
    \ s1_r0(1, [](int, int) { return OnlyLess{0}; }, std::less<>(), 0);\n        assert(s1_r0.query(0)\
    \ == 0);\n    }\n\n    // 2. Random concave Monge (min) & convex Monge (max),\
    \ 2-arg, 3-arg, r0 = 0, r0 = k\n    for (int n : {1, 2, 3, 4, 5, 8, 15, 16, 33,\
    \ 80}) {\n        for (int tc = 0; tc < 10; ++tc) {\n            std::vector<std::vector<long\
    \ long>> W(n + 1, std::vector<long long>(n + 1, 0));\n            for (int i =\
    \ 0; i <= n; ++i) W[0][i] = int(rng() % 21) - 10;\n            for (int j = 0;\
    \ j <= n; ++j) W[j][0] = int(rng() % 21) - 10;\n            for (int j = 1; j\
    \ <= n; ++j)\n                for (int i = 1; i <= n; ++i) {\n               \
    \     long long d = int(rng() % 5); // cross-diff >= 0 => concave Monge\n    \
    \                W[j][i] = W[j][i - 1] + W[j - 1][i] - W[j - 1][i - 1] + d;\n\
    \                }\n\n            std::vector<long long> extra(n + 1);\n     \
    \       for (int i = 0; i <= n; ++i) extra[i] = int(rng() % 11) - 5;\n\n     \
    \       // 2a. 2-arg concave min DP\n            std::vector<long long> dp(n +\
    \ 1, 0), brute(n + 1, 0);\n            dp[0] = brute[0] = extra[0];\n        \
    \    MonotoneConcave1D1D solver_min(n, [&](int i, int j) {\n                assert(0\
    \ <= j && j < i && i <= n);\n                return dp[j] + W[j][i];\n       \
    \     });\n            for (int i = 1; i <= n; ++i) {\n                int got\
    \ = solver_min.query(i);\n                int best = 0;\n                for (int\
    \ j = 1; j < i; ++j)\n                    if (brute[j] + W[j][i] < brute[best]\
    \ + W[best][i]) best = j;\n                assert(got == best);\n            \
    \    dp[i] = dp[got] + W[got][i] + extra[i];\n                brute[i] = brute[best]\
    \ + W[best][i] + extra[i];\n            }\n\n            // 2b. 2-arg convex max\
    \ DP with std::greater<>()\n            std::fill(dp.begin(), dp.end(), 0);\n\
    \            std::fill(brute.begin(), brute.end(), 0);\n            dp[0] = brute[0]\
    \ = extra[0];\n            MonotoneConcave1D1D solver_max(n, [&](int i, int j)\
    \ {\n                assert(0 <= j && j < i && i <= n);\n                return\
    \ dp[j] - W[j][i];\n            }, std::greater<>());\n            for (int i\
    \ = 1; i <= n; ++i) {\n                int got = solver_max.query(i);\n      \
    \          int best = 0;\n                for (int j = 1; j < i; ++j)\n      \
    \              if (brute[j] - W[j][i] > brute[best] - W[best][i]) best = j;\n\
    \                assert(got == best);\n                dp[i] = dp[got] - W[got][i]\
    \ + extra[i];\n                brute[i] = brute[best] - W[best][i] + extra[i];\n\
    \            }\n\n            // 2c. 3-arg select with r0 = 0\n            MonotoneConcave1D1D\
    \ solver_sel(n, [&](int i, int u, int v) {\n                assert(0 <= u && u\
    \ < v && v <= i && i < n);\n                return W[v][i] < W[u][i];\n      \
    \      }, std::less<>(), 0);\n            for (int i = 0; i < n; ++i) {\n    \
    \            int got = solver_sel.query(i);\n                int best = 0;\n \
    \               for (int j = 1; j <= i; ++j)\n                    if (W[j][i]\
    \ < W[best][i]) best = j;\n                assert(got == best);\n            }\n\
    \n            // 2d. Delayed transition r0 = k\n            if (n >= 3) {\n  \
    \              int k = int(rng() % (n - 1)) + 2;\n                std::fill(dp.begin(),\
    \ dp.end(), 0);\n                std::fill(brute.begin(), brute.end(), 0);\n \
    \               for (int i = 0; i < k; ++i) dp[i] = brute[i] = extra[i];\n   \
    \             MonotoneConcave1D1D solver_del(n - k + 1, [&](int i, int j) {\n\
    \                    return dp[j] + W[j][i];\n                }, std::less<>(),\
    \ k);\n                for (int i = k; i <= n; ++i) {\n                    int\
    \ got = solver_del.query(i);\n                    int best = 0;\n            \
    \        for (int j = 1; j <= i - k; ++j)\n                        if (brute[j]\
    \ + W[j][i] < brute[best] + W[best][i]) best = j;\n                    assert(got\
    \ == best);\n                    dp[i] = dp[got] + W[got][i] + extra[i];\n   \
    \                 brute[i] = brute[best] + W[best][i] + extra[i];\n          \
    \      }\n            }\n        }\n    }\n\n    // 3. 4-arg find_split with SegmentTree::range_left_search\n\
    \    //    dp[i] = min_{0 <= j < i} (dp[j] + m[j] * A[i] + b[j]), where A[i] is\
    \ non-decreasing\n    //    and m[j] is strictly increasing => u <= v at x iff\
    \ (m[v] - m[u]) * A[x] >= (dp[u] + b[u]) - (dp[v] + b[v]).\n    for (int tc =\
    \ 0; tc < 50; ++tc) {\n        int n = int(rng() % 80) + 1;\n        std::vector<long\
    \ long> A(n + 1, 0), slope(n, 0), intercept(n, 0);\n        for (int i = 1; i\
    \ <= n; ++i) A[i] = A[i - 1] + int(rng() % 5);\n        slope[0] = int(rng() %\
    \ 5) + 1;\n        for (int j = 1; j < n; ++j) slope[j] = slope[j - 1] + int(rng()\
    \ % 5) + 1;\n        for (int j = 0; j < n; ++j) intercept[j] = int(rng() % 41)\
    \ - 20;\n\n        SimpleSeg seg(A);\n        std::vector<long long> dp(n + 1,\
    \ 0), brute(n + 1, 0);\n        auto eval = [&](int i, int j) { return dp[j] +\
    \ slope[j] * A[i] + intercept[j]; };\n\n        MonotoneConcave1D1D solver(n,\
    \ [&](int u, int v, int l, int r) {\n            long long num = (dp[u] + intercept[u])\
    \ - (dp[v] + intercept[v]);\n            long long den = slope[v] - slope[u];\
    \ // > 0\n            // Need den * A[x] >= num <=> A[x] >= ceil(num / den)\n\
    \            long long q = num >= 0 ? (num + den - 1) / den : -((-num) / den);\n\
    \            return seg.range_left_search([&](long long node_max) {\n        \
    \        return node_max >= q;\n            }, l, r);\n        });\n\n       \
    \ for (int i = 1; i <= n; ++i) {\n            int got = solver.query(i);\n   \
    \         int best = 0;\n            for (int j = 1; j < i; ++j)\n           \
    \     if (brute[j] + slope[j] * A[i] + intercept[j] < brute[best] + slope[best]\
    \ * A[i] + intercept[best])\n                    best = j;\n            assert(got\
    \ == best);\n            dp[i] = eval(i, got);\n            brute[i] = brute[best]\
    \ + slope[best] * A[i] + intercept[best];\n        }\n    }\n\n    // 4. Manual\
    \ push + get_argmin (multiple pushes / skipped rows)\n    for (int tc = 0; tc\
    \ < 30; ++tc) {\n        int n = int(rng() % 30) + 1;\n        int m = int(rng()\
    \ % 30) + 1;\n        std::vector<std::vector<long long>> M(n, std::vector<long\
    \ long>(m, 0));\n        for (int i = 0; i < n; ++i) M[i][0] = int(rng() % 11)\
    \ - 5;\n        for (int j = 0; j < m; ++j) M[0][j] = int(rng() % 11) - 5;\n \
    \       for (int i = 1; i < n; ++i)\n            for (int j = 1; j < m; ++j)\n\
    \                M[i][j] = M[i][j - 1] + M[i - 1][j] - M[i - 1][j - 1] + int(rng()\
    \ % 4);\n\n        MonotoneConcave1D1D solver(n, [&](int r, int c) { return M[r][c];\
    \ }, std::less<>(), 0);\n        std::vector<int> pushed;\n        int nxt = 0;\n\
    \        for (int r = 0; r < n; ++r) {\n            int cnt = (r == 0 ? 1 : int(rng()\
    \ % 3));\n            while (cnt-- && nxt < m) {\n                solver.push(nxt);\n\
    \                pushed.push_back(nxt);\n                ++nxt;\n            }\n\
    \            int got = solver.get_argmin();\n            int best = pushed[0];\n\
    \            for (int c : pushed)\n                if (M[r][c] < M[r][best]) best\
    \ = c;\n            assert(got == best);\n        }\n    }\n}\n\nint main() {\n\
    \    test();\n    int a, b;\n    std::cin >> a >> b;\n    std::cout << a + b <<\
    \ \"\\n\";\n}\n"
  dependsOn:
  - assumption.hpp
  - Sequence/MonotoneConcave1D1D.hpp
  - Sequence/monotone_split.hpp
  isVerificationFile: true
  path: test/0_custom/MonotoneConcave1D1D.test.cpp
  requiredBy: []
  timestamp: '2026-12-01 19:50:27+08:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/0_custom/MonotoneConcave1D1D.test.cpp
layout: document
redirect_from:
- /verify/test/0_custom/MonotoneConcave1D1D.test.cpp
- /verify/test/0_custom/MonotoneConcave1D1D.test.cpp.html
title: test/0_custom/MonotoneConcave1D1D.test.cpp
---
