---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Sequence/SMAWK.hpp
    title: SMAWK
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
    PROBLEM: https://judge.yosupo.jp/problem/min_plus_convolution_convex_convex
    links:
    - https://judge.yosupo.jp/problem/min_plus_convolution_convex_convex
  bundledCode: "#line 1 \"test/1_library_checker/convolution/min_plus_convolution_convex_convex.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/min_plus_convolution_convex_convex\"\
    \n#line 2 \"assumption.hpp\"\n\n#include <cassert>\n#include <bits/stdc++.h>\n\
    #line 3 \"test/1_library_checker/convolution/min_plus_convolution_convex_convex.test.cpp\"\
    \n\n#line 2 \"Sequence/SMAWK.hpp\"\n\n// Supports both:\n// - f(r, c): value function,\
    \ compared by comp (default std::less<> -> leftmost min)\n// - select(r, u, v):\
    \ for u < v, returns true iff v is strictly better than u in row r\n// Required:\
    \ for all r0 < r1, u < v: select(r0, u, v) => select(r1, u, v)\ntemplate<typename\
    \ F, typename Compare = std::less<>>\nstd::vector<int> SMAWK(int n, int m, F &&f,\
    \ Compare comp = Compare()) {\n    assert(n >= 0 && m >= 0);\n    if (n == 0)\
    \ return {};\n    assert(m > 0);\n    auto select = [&](int r, int u, int v) ->\
    \ bool {\n        if constexpr (std::invocable<F&, int, int, int>) return f(r,\
    \ u, v);\n        else return comp(f(r, v), f(r, u));\n    };\n    auto solve\
    \ = [&](auto &&self, int r0, int step, int rn, const std::vector<int> &c) -> std::vector<int>\
    \ {\n        std::vector<int> c2;\n        c2.reserve(std::min<int>(rn, c.size()));\n\
    \        for (int i : c) {\n            while (!c2.empty() && select(r0 + int(c2.size()\
    \ - 1) * step, c2.back(), i)) c2.pop_back();\n            if (int(c2.size()) <\
    \ rn) c2.push_back(i);\n        }\n        if (rn == 1) return {c2[0]};\n    \
    \    auto a2 = self(self, r0 + step, step * 2, rn / 2, c2);\n        std::vector<int>\
    \ ans(rn);\n        for (int i = 0; i < int(a2.size()); ++i) ans[i * 2 + 1] =\
    \ a2[i];\n        for (int i = 0, j = 0; i < rn; i += 2) {\n            ans[i]\
    \ = c2[j];\n            const int end = i + 1 == rn ? c2.back() : ans[i + 1];\n\
    \            assert(c2[j] <= end);\n            while (c2[j] < end)\n        \
    \        if (select(r0 + i * step, ans[i], c2[++j])) ans[i] = c2[j];\n       \
    \ }\n        return ans;\n    };\n    std::vector<int> col(m);\n    std::iota(col.begin(),\
    \ col.end(), 0);\n    return solve(solve, 0, 1, n, col);\n}\n#line 5 \"test/1_library_checker/convolution/min_plus_convolution_convex_convex.test.cpp\"\
    \n\nint main() {\n    std::ios::sync_with_stdio(0), std::cin.tie(0);\n    int\
    \ n, m;\n    std::cin >> n >> m;\n    std::vector<int> a(n), b(m);\n    for (int\
    \ &i : a)\n        std::cin >> i;\n    for (int &i : b)\n        std::cin >> i;\n\
    \    auto select = [&](int i, int u, int v) {\n        if (i - u >= n) return\
    \ true;\n        if (i - v < 0) return false;\n        return b[v] + a[i - v]\
    \ < b[u] + a[i - u];\n    };\n    auto c = SMAWK(n + m - 1, m, select);\n    for\
    \ (int i = 0; i < int(c.size()); ++i)\n        std::cout << b[c[i]] + a[i - c[i]]\
    \ << \" \\n\"[i + 1 == int(c.size())];\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/min_plus_convolution_convex_convex\"\
    \n#include \"assumption.hpp\"\n\n#include \"Sequence/SMAWK.hpp\"\n\nint main()\
    \ {\n    std::ios::sync_with_stdio(0), std::cin.tie(0);\n    int n, m;\n    std::cin\
    \ >> n >> m;\n    std::vector<int> a(n), b(m);\n    for (int &i : a)\n       \
    \ std::cin >> i;\n    for (int &i : b)\n        std::cin >> i;\n    auto select\
    \ = [&](int i, int u, int v) {\n        if (i - u >= n) return true;\n       \
    \ if (i - v < 0) return false;\n        return b[v] + a[i - v] < b[u] + a[i -\
    \ u];\n    };\n    auto c = SMAWK(n + m - 1, m, select);\n    for (int i = 0;\
    \ i < int(c.size()); ++i)\n        std::cout << b[c[i]] + a[i - c[i]] << \" \\\
    n\"[i + 1 == int(c.size())];\n}\n"
  dependsOn:
  - assumption.hpp
  - Sequence/SMAWK.hpp
  isVerificationFile: true
  path: test/1_library_checker/convolution/min_plus_convolution_convex_convex.test.cpp
  requiredBy: []
  timestamp: '2026-12-01 16:20:33+08:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/1_library_checker/convolution/min_plus_convolution_convex_convex.test.cpp
layout: document
redirect_from:
- /verify/test/1_library_checker/convolution/min_plus_convolution_convex_convex.test.cpp
- /verify/test/1_library_checker/convolution/min_plus_convolution_convex_convex.test.cpp.html
title: test/1_library_checker/convolution/min_plus_convolution_convex_convex.test.cpp
---
