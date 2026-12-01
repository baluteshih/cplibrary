---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: Sequence/MonotoneConcave1D1D.hpp
    title: Monotone Concave 1D/1D DP
  - icon: ':heavy_check_mark:'
    path: Sequence/MonotoneConvex1D1D.hpp
    title: Monotone Convex 1D/1D DP
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/0_custom/MonotoneConcave1D1D.test.cpp
    title: test/0_custom/MonotoneConcave1D1D.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/0_custom/MonotoneConvex1D1D.test.cpp
    title: test/0_custom/MonotoneConvex1D1D.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Sequence/monotone_split.hpp\"\n\n// Given u < v and half-open\
    \ [l, r) (l < r), finds the smallest x in [l, r)\n// where the takeover occurs,\
    \ or returns r if none.\n// - QueueMode = true  (Convex Min / Concave Max): takeover\
    \ = v is strictly better than u\n// - QueueMode = false (Concave Min / Convex\
    \ Max): takeover = u is better than or equal to v\ntemplate<bool QueueMode, typename\
    \ F, typename Compare = std::less<>>\nint monotone_split(F &f, Compare &comp,\
    \ int u, int v, int l, int r) {\n    assert(l < r);\n    if constexpr (std::invocable<F&,\
    \ int, int, int, int>) {\n        int res = f(u, v, l, r);\n        assert(l <=\
    \ res && res <= r);\n        return res;\n    } else {\n        auto cond = [&](int\
    \ x) -> bool {\n            bool v_better;\n            if constexpr (std::invocable<F&,\
    \ int, int, int>) v_better = f(x, u, v);\n            else v_better = comp(f(x,\
    \ v), f(x, u));\n            return QueueMode ? v_better : !v_better;\n      \
    \  };\n        if (cond(l)) return l;\n        if (l + 1 == r || !cond(r - 1))\
    \ return r;\n        int lo = l + 1, hi = r - 1;\n        while (lo < hi) {\n\
    \            int mid = lo + (hi - lo) / 2;\n            if (cond(mid)) hi = mid;\n\
    \            else lo = mid + 1;\n        }\n        return lo;\n    }\n}\n"
  code: "#pragma once\n\n// Given u < v and half-open [l, r) (l < r), finds the smallest\
    \ x in [l, r)\n// where the takeover occurs, or returns r if none.\n// - QueueMode\
    \ = true  (Convex Min / Concave Max): takeover = v is strictly better than u\n\
    // - QueueMode = false (Concave Min / Convex Max): takeover = u is better than\
    \ or equal to v\ntemplate<bool QueueMode, typename F, typename Compare = std::less<>>\n\
    int monotone_split(F &f, Compare &comp, int u, int v, int l, int r) {\n    assert(l\
    \ < r);\n    if constexpr (std::invocable<F&, int, int, int, int>) {\n       \
    \ int res = f(u, v, l, r);\n        assert(l <= res && res <= r);\n        return\
    \ res;\n    } else {\n        auto cond = [&](int x) -> bool {\n            bool\
    \ v_better;\n            if constexpr (std::invocable<F&, int, int, int>) v_better\
    \ = f(x, u, v);\n            else v_better = comp(f(x, v), f(x, u));\n       \
    \     return QueueMode ? v_better : !v_better;\n        };\n        if (cond(l))\
    \ return l;\n        if (l + 1 == r || !cond(r - 1)) return r;\n        int lo\
    \ = l + 1, hi = r - 1;\n        while (lo < hi) {\n            int mid = lo +\
    \ (hi - lo) / 2;\n            if (cond(mid)) hi = mid;\n            else lo =\
    \ mid + 1;\n        }\n        return lo;\n    }\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: Sequence/monotone_split.hpp
  requiredBy:
  - Sequence/MonotoneConcave1D1D.hpp
  - Sequence/MonotoneConvex1D1D.hpp
  timestamp: '2026-12-01 16:55:45+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/0_custom/MonotoneConcave1D1D.test.cpp
  - test/0_custom/MonotoneConvex1D1D.test.cpp
documentation_of: Sequence/monotone_split.hpp
layout: document
redirect_from:
- /library/Sequence/monotone_split.hpp
- /library/Sequence/monotone_split.hpp.html
title: Sequence/monotone_split.hpp
---
