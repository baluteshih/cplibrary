---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: Enumerate/distinct_subsequences.hpp
    title: Enumerate/distinct_subsequences.hpp
  - icon: ':x:'
    path: Sequence/longest_increasing_subsequence.hpp
    title: Sequence/longest_increasing_subsequence.hpp
  _extendedVerifiedWith:
  - icon: ':x:'
    path: test/1_library_checker/other/longest_increasing_subsequence.test.cpp
    title: test/1_library_checker/other/longest_increasing_subsequence.test.cpp
  _isVerificationFailed: true
  _pathExtension: hpp
  _verificationStatusIcon: ':x:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Algebra/Monoid/max_v.hpp\"\n\ntemplate<typename T, T neginf\
    \ = std::numeric_limits<T>::lowest() / 2>\nstruct max_v {\n    T val;\n    max_v(T\
    \ _val = neginf): val(_val) {}\n    max_v operator+(const max_v &rhs) const {\n\
    \        return max_v(std::max(val, rhs.val));\n    }\n    friend std::ostream&\
    \ operator<<(std::ostream& os, const max_v &v) {\n        os << v.val;\n     \
    \   return os;\n    }\n    friend std::istream& operator>>(std::istream& is, max_v\
    \ &v) {\n        is >> v.val;\n        return is;\n    }\n};\n"
  code: "#pragma once\n\ntemplate<typename T, T neginf = std::numeric_limits<T>::lowest()\
    \ / 2>\nstruct max_v {\n    T val;\n    max_v(T _val = neginf): val(_val) {}\n\
    \    max_v operator+(const max_v &rhs) const {\n        return max_v(std::max(val,\
    \ rhs.val));\n    }\n    friend std::ostream& operator<<(std::ostream& os, const\
    \ max_v &v) {\n        os << v.val;\n        return os;\n    }\n    friend std::istream&\
    \ operator>>(std::istream& is, max_v &v) {\n        is >> v.val;\n        return\
    \ is;\n    }\n};\n"
  dependsOn: []
  isVerificationFile: false
  path: Algebra/Monoid/max_v.hpp
  requiredBy:
  - Enumerate/distinct_subsequences.hpp
  - Sequence/longest_increasing_subsequence.hpp
  timestamp: '2026-12-17 00:32:39+08:00'
  verificationStatus: LIBRARY_ALL_WA
  verifiedWith:
  - test/1_library_checker/other/longest_increasing_subsequence.test.cpp
documentation_of: Algebra/Monoid/max_v.hpp
layout: document
redirect_from:
- /library/Algebra/Monoid/max_v.hpp
- /library/Algebra/Monoid/max_v.hpp.html
title: Algebra/Monoid/max_v.hpp
---
