---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Sequence/LARSCH.hpp
    title: LARSCH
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
  bundledCode: "#line 1 \"test/0_custom/LARSCH.test.cpp\"\n#define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\
    \n#line 2 \"assumption.hpp\"\n\n#include <cassert>\n#include <bits/stdc++.h>\n\
    #line 3 \"test/0_custom/LARSCH.test.cpp\"\n\n#line 2 \"Sequence/LARSCH.hpp\"\n\
    \n// source: https://noshi91.hatenablog.com/entry/2023/02/18/005856\n\n// Online\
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
    \    }\n};\n#line 5 \"test/0_custom/LARSCH.test.cpp\"\n\nstruct OnlyLess {\n \
    \   long long v;\n    bool operator<(const OnlyLess &o) const { return v < o.v;\
    \ }\n};\n\nvoid test() {\n    std::mt19937_64 rng(880301);\n\n    // 1. Edge cases:\
    \ n = 0, n = 1, custom struct with only operator<\n    {\n        LARSCH l0(0,\
    \ [](int, int) { return 0; });\n        (void)l0;\n        LARSCH l1(1, [](int,\
    \ int) { return OnlyLess{0}; });\n        assert(l1.query(1) == 0);\n        LARSCH\
    \ l1_r0(1, [](int, int) { return OnlyLess{0}; }, std::less<>(), 0);\n        assert(l1_r0.query(0)\
    \ == 0);\n    }\n\n    // 2. Random convex/concave Monge online 1D/1D DP (including\
    \ ties & non-power-of-2 sizes)\n    for (int n : {1, 2, 3, 4, 5, 6, 7, 8, 9, 15,\
    \ 16, 17, 31, 32, 33, 64, 100}) {\n        for (int tc = 0; tc < 10; ++tc) {\n\
    \            // Generate random convex Monge weight matrix W[j][i] for 0 <= j\
    \ <= i <= n\n            std::vector<std::vector<long long>> W(n + 1, std::vector<long\
    \ long>(n + 1, 0));\n            for (int i = 0; i <= n; ++i) W[0][i] = int(rng()\
    \ % 21) - 10;\n            for (int j = 0; j <= n; ++j) W[j][0] = int(rng() %\
    \ 21) - 10;\n            for (int j = 1; j <= n; ++j)\n                for (int\
    \ i = 1; i <= n; ++i) {\n                    long long d = int(rng() % 5); //\
    \ cross-diff <= 0 => convex Monge\n                    W[j][i] = W[j][i - 1] +\
    \ W[j - 1][i] - W[j - 1][i - 1] - d;\n                }\n\n            // 2a.\
    \ Minimization DP: dp[i] = min_{0 <= j < i} (dp[j] + W[j][i]) + extra[i]\n   \
    \         std::vector<long long> extra(n + 1);\n            for (int i = 0; i\
    \ <= n; ++i) extra[i] = int(rng() % 11) - 5;\n\n            std::vector<long long>\
    \ dp(n + 1, 0), brute(n + 1, 0);\n            dp[0] = brute[0] = extra[0];\n \
    \           auto f_min = [&](int i, int j) {\n                assert(0 <= j &&\
    \ j < i && i <= n);\n                return dp[j] + W[j][i];\n            };\n\
    \            LARSCH solver_min(n, f_min);\n            for (int i = 1; i <= n;\
    \ ++i) {\n                int got = solver_min.query(i);\n                int\
    \ best = 0;\n                for (int j = 1; j < i; ++j)\n                   \
    \ if (brute[j] + W[j][i] < brute[best] + W[best][i]) best = j;\n             \
    \   assert(got == best);\n                dp[i] = dp[got] + W[got][i] + extra[i];\n\
    \                brute[i] = brute[best] + W[best][i] + extra[i];\n           \
    \ }\n\n            // 2b. Maximization DP with std::greater<>() on negated W (concave\
    \ Monge)\n            std::fill(dp.begin(), dp.end(), 0);\n            std::fill(brute.begin(),\
    \ brute.end(), 0);\n            dp[0] = brute[0] = extra[0];\n            auto\
    \ f_max = [&](int i, int j) {\n                assert(0 <= j && j < i && i <=\
    \ n);\n                return dp[j] - W[j][i];\n            };\n            LARSCH\
    \ solver_max(n, f_max, std::greater<>());\n            for (int i = 1; i <= n;\
    \ ++i) {\n                int got = solver_max.query(i);\n                int\
    \ best = 0;\n                for (int j = 1; j < i; ++j)\n                   \
    \ if (brute[j] - W[j][i] > brute[best] - W[best][i]) best = j;\n             \
    \   assert(got == best);\n                dp[i] = dp[got] - W[got][i] + extra[i];\n\
    \                brute[i] = brute[best] - W[best][i] + extra[i];\n           \
    \ }\n\n            // 2c. r0 = 0 (0 <= j <= i, i = 0..n-1) with select(i, u, v)\n\
    \            LARSCH solver_sel(n, [&](int i, int u, int v) {\n               \
    \ assert(0 <= u && u < v && v <= i && i < n);\n                return W[v][i]\
    \ < W[u][i];\n            }, std::less<>(), 0);\n            for (int i = 0; i\
    \ < n; ++i) {\n                int got = solver_sel.query(i);\n              \
    \  int best = 0;\n                for (int j = 1; j <= i; ++j)\n             \
    \       if (W[j][i] < W[best][i]) best = j;\n                assert(got == best);\n\
    \            }\n\n            // 2d. Delayed transition r0 = k (0 <= j <= i -\
    \ k, i = k..n)\n            if (n >= 3) {\n                int k = int(rng() %\
    \ (n - 1)) + 2;\n                std::fill(dp.begin(), dp.end(), 0);\n       \
    \         std::fill(brute.begin(), brute.end(), 0);\n                for (int\
    \ i = 0; i < k; ++i) dp[i] = brute[i] = extra[i];\n                auto f_del\
    \ = [&](int i, int j) {\n                    assert(0 <= j && j <= i - k && i\
    \ <= n);\n                    return dp[j] + W[j][i];\n                };\n  \
    \              LARSCH solver_del(n - k + 1, f_del, std::less<>(), k);\n      \
    \          for (int i = k; i <= n; ++i) {\n                    int got = solver_del.query(i);\n\
    \                    int best = 0;\n                    for (int j = 1; j <= i\
    \ - k; ++j)\n                        if (brute[j] + W[j][i] < brute[best] + W[best][i])\
    \ best = j;\n                    assert(got == best);\n                    dp[i]\
    \ = dp[got] + W[got][i] + extra[i];\n                    brute[i] = brute[best]\
    \ + W[best][i] + extra[i];\n                }\n            }\n        }\n    }\n\
    \n    // 3. Manual push + get_argmin (irregular / skipped columns + multiple pushes\
    \ per row)\n    for (int tc = 0; tc < 50; ++tc) {\n        int n = int(rng() %\
    \ 40) + 1;\n        int m = int(rng() % 40) + 1;\n        std::vector<std::vector<long\
    \ long>> M(n, std::vector<long long>(m, 0));\n        for (int i = 0; i < n; ++i)\
    \ M[i][0] = int(rng() % 11) - 5;\n        for (int j = 0; j < m; ++j) M[0][j]\
    \ = int(rng() % 11) - 5;\n        for (int i = 1; i < n; ++i)\n            for\
    \ (int j = 1; j < m; ++j) {\n                long long d = int(rng() % 4);\n \
    \               M[i][j] = M[i][j - 1] + M[i - 1][j] - M[i - 1][j - 1] - d;\n \
    \           }\n\n        LARSCH solver(n, [&](int r, int c) { return M[r][c];\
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
    \n\n#include \"Sequence/LARSCH.hpp\"\n\nstruct OnlyLess {\n    long long v;\n\
    \    bool operator<(const OnlyLess &o) const { return v < o.v; }\n};\n\nvoid test()\
    \ {\n    std::mt19937_64 rng(880301);\n\n    // 1. Edge cases: n = 0, n = 1, custom\
    \ struct with only operator<\n    {\n        LARSCH l0(0, [](int, int) { return\
    \ 0; });\n        (void)l0;\n        LARSCH l1(1, [](int, int) { return OnlyLess{0};\
    \ });\n        assert(l1.query(1) == 0);\n        LARSCH l1_r0(1, [](int, int)\
    \ { return OnlyLess{0}; }, std::less<>(), 0);\n        assert(l1_r0.query(0) ==\
    \ 0);\n    }\n\n    // 2. Random convex/concave Monge online 1D/1D DP (including\
    \ ties & non-power-of-2 sizes)\n    for (int n : {1, 2, 3, 4, 5, 6, 7, 8, 9, 15,\
    \ 16, 17, 31, 32, 33, 64, 100}) {\n        for (int tc = 0; tc < 10; ++tc) {\n\
    \            // Generate random convex Monge weight matrix W[j][i] for 0 <= j\
    \ <= i <= n\n            std::vector<std::vector<long long>> W(n + 1, std::vector<long\
    \ long>(n + 1, 0));\n            for (int i = 0; i <= n; ++i) W[0][i] = int(rng()\
    \ % 21) - 10;\n            for (int j = 0; j <= n; ++j) W[j][0] = int(rng() %\
    \ 21) - 10;\n            for (int j = 1; j <= n; ++j)\n                for (int\
    \ i = 1; i <= n; ++i) {\n                    long long d = int(rng() % 5); //\
    \ cross-diff <= 0 => convex Monge\n                    W[j][i] = W[j][i - 1] +\
    \ W[j - 1][i] - W[j - 1][i - 1] - d;\n                }\n\n            // 2a.\
    \ Minimization DP: dp[i] = min_{0 <= j < i} (dp[j] + W[j][i]) + extra[i]\n   \
    \         std::vector<long long> extra(n + 1);\n            for (int i = 0; i\
    \ <= n; ++i) extra[i] = int(rng() % 11) - 5;\n\n            std::vector<long long>\
    \ dp(n + 1, 0), brute(n + 1, 0);\n            dp[0] = brute[0] = extra[0];\n \
    \           auto f_min = [&](int i, int j) {\n                assert(0 <= j &&\
    \ j < i && i <= n);\n                return dp[j] + W[j][i];\n            };\n\
    \            LARSCH solver_min(n, f_min);\n            for (int i = 1; i <= n;\
    \ ++i) {\n                int got = solver_min.query(i);\n                int\
    \ best = 0;\n                for (int j = 1; j < i; ++j)\n                   \
    \ if (brute[j] + W[j][i] < brute[best] + W[best][i]) best = j;\n             \
    \   assert(got == best);\n                dp[i] = dp[got] + W[got][i] + extra[i];\n\
    \                brute[i] = brute[best] + W[best][i] + extra[i];\n           \
    \ }\n\n            // 2b. Maximization DP with std::greater<>() on negated W (concave\
    \ Monge)\n            std::fill(dp.begin(), dp.end(), 0);\n            std::fill(brute.begin(),\
    \ brute.end(), 0);\n            dp[0] = brute[0] = extra[0];\n            auto\
    \ f_max = [&](int i, int j) {\n                assert(0 <= j && j < i && i <=\
    \ n);\n                return dp[j] - W[j][i];\n            };\n            LARSCH\
    \ solver_max(n, f_max, std::greater<>());\n            for (int i = 1; i <= n;\
    \ ++i) {\n                int got = solver_max.query(i);\n                int\
    \ best = 0;\n                for (int j = 1; j < i; ++j)\n                   \
    \ if (brute[j] - W[j][i] > brute[best] - W[best][i]) best = j;\n             \
    \   assert(got == best);\n                dp[i] = dp[got] - W[got][i] + extra[i];\n\
    \                brute[i] = brute[best] - W[best][i] + extra[i];\n           \
    \ }\n\n            // 2c. r0 = 0 (0 <= j <= i, i = 0..n-1) with select(i, u, v)\n\
    \            LARSCH solver_sel(n, [&](int i, int u, int v) {\n               \
    \ assert(0 <= u && u < v && v <= i && i < n);\n                return W[v][i]\
    \ < W[u][i];\n            }, std::less<>(), 0);\n            for (int i = 0; i\
    \ < n; ++i) {\n                int got = solver_sel.query(i);\n              \
    \  int best = 0;\n                for (int j = 1; j <= i; ++j)\n             \
    \       if (W[j][i] < W[best][i]) best = j;\n                assert(got == best);\n\
    \            }\n\n            // 2d. Delayed transition r0 = k (0 <= j <= i -\
    \ k, i = k..n)\n            if (n >= 3) {\n                int k = int(rng() %\
    \ (n - 1)) + 2;\n                std::fill(dp.begin(), dp.end(), 0);\n       \
    \         std::fill(brute.begin(), brute.end(), 0);\n                for (int\
    \ i = 0; i < k; ++i) dp[i] = brute[i] = extra[i];\n                auto f_del\
    \ = [&](int i, int j) {\n                    assert(0 <= j && j <= i - k && i\
    \ <= n);\n                    return dp[j] + W[j][i];\n                };\n  \
    \              LARSCH solver_del(n - k + 1, f_del, std::less<>(), k);\n      \
    \          for (int i = k; i <= n; ++i) {\n                    int got = solver_del.query(i);\n\
    \                    int best = 0;\n                    for (int j = 1; j <= i\
    \ - k; ++j)\n                        if (brute[j] + W[j][i] < brute[best] + W[best][i])\
    \ best = j;\n                    assert(got == best);\n                    dp[i]\
    \ = dp[got] + W[got][i] + extra[i];\n                    brute[i] = brute[best]\
    \ + W[best][i] + extra[i];\n                }\n            }\n        }\n    }\n\
    \n    // 3. Manual push + get_argmin (irregular / skipped columns + multiple pushes\
    \ per row)\n    for (int tc = 0; tc < 50; ++tc) {\n        int n = int(rng() %\
    \ 40) + 1;\n        int m = int(rng() % 40) + 1;\n        std::vector<std::vector<long\
    \ long>> M(n, std::vector<long long>(m, 0));\n        for (int i = 0; i < n; ++i)\
    \ M[i][0] = int(rng() % 11) - 5;\n        for (int j = 0; j < m; ++j) M[0][j]\
    \ = int(rng() % 11) - 5;\n        for (int i = 1; i < n; ++i)\n            for\
    \ (int j = 1; j < m; ++j) {\n                long long d = int(rng() % 4);\n \
    \               M[i][j] = M[i][j - 1] + M[i - 1][j] - M[i - 1][j - 1] - d;\n \
    \           }\n\n        LARSCH solver(n, [&](int r, int c) { return M[r][c];\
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
  - Sequence/LARSCH.hpp
  isVerificationFile: true
  path: test/0_custom/LARSCH.test.cpp
  requiredBy: []
  timestamp: '2026-12-01 19:50:27+08:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/0_custom/LARSCH.test.cpp
layout: document
redirect_from:
- /verify/test/0_custom/LARSCH.test.cpp
- /verify/test/0_custom/LARSCH.test.cpp.html
title: test/0_custom/LARSCH.test.cpp
---
