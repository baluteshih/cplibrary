---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: Sequence/count_subset_sum.hpp
    title: Sequence/count_subset_sum.hpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Enumerate/subset_sums.hpp\"\n\ntemplate<typename SumT =\
    \ void, typename T>\nauto subset_sums(const std::vector<T> &arr) {\n    using\
    \ S = std::conditional_t<std::is_void_v<SumT>, T, SumT>;\n    std::vector<S> res;\n\
    \    assert(arr.size() < std::numeric_limits<std::size_t>::digits);\n    res.reserve(std::size_t(1)\
    \ << arr.size());\n    auto dfs = [&](auto &self, int u, const S &sum) -> void\
    \ {\n        if (u == int(arr.size())) return res.push_back(sum);\n        self(self,\
    \ u + 1, sum + S(arr[u]));\n        self(self, u + 1, sum);\n    };\n    dfs(dfs,\
    \ 0, S());\n    return res;\n}\n"
  code: "#pragma once\n\ntemplate<typename SumT = void, typename T>\nauto subset_sums(const\
    \ std::vector<T> &arr) {\n    using S = std::conditional_t<std::is_void_v<SumT>,\
    \ T, SumT>;\n    std::vector<S> res;\n    assert(arr.size() < std::numeric_limits<std::size_t>::digits);\n\
    \    res.reserve(std::size_t(1) << arr.size());\n    auto dfs = [&](auto &self,\
    \ int u, const S &sum) -> void {\n        if (u == int(arr.size())) return res.push_back(sum);\n\
    \        self(self, u + 1, sum + S(arr[u]));\n        self(self, u + 1, sum);\n\
    \    };\n    dfs(dfs, 0, S());\n    return res;\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: Enumerate/subset_sums.hpp
  requiredBy:
  - Sequence/count_subset_sum.hpp
  timestamp: '2026-12-11 20:08:22+08:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: Enumerate/subset_sums.hpp
layout: document
redirect_from:
- /library/Enumerate/subset_sums.hpp
- /library/Enumerate/subset_sums.hpp.html
title: Enumerate/subset_sums.hpp
---
