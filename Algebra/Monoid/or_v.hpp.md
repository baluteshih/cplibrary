---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Algebra/Monoid/or_v.hpp\"\n\ntemplate<typename T>\nstruct\
    \ or_v {\n    T val;\n    or_v(T _val = 0): val(_val) {}\n    or_v operator+(const\
    \ or_v &rhs) const {\n        return or_v(val | rhs.val);\n    }\n    friend std::ostream&\
    \ operator<<(std::ostream& os, const or_v &v) {\n        os << v.val;\n      \
    \  return os;\n    }\n    friend std::istream& operator>>(std::istream& is, or_v\
    \ &v) {\n        is >> v.val;\n        return is;\n    }\n    operator T() const\
    \ {\n        return val;\n    }\n};\n"
  code: "#pragma once\n\ntemplate<typename T>\nstruct or_v {\n    T val;\n    or_v(T\
    \ _val = 0): val(_val) {}\n    or_v operator+(const or_v &rhs) const {\n     \
    \   return or_v(val | rhs.val);\n    }\n    friend std::ostream& operator<<(std::ostream&\
    \ os, const or_v &v) {\n        os << v.val;\n        return os;\n    }\n    friend\
    \ std::istream& operator>>(std::istream& is, or_v &v) {\n        is >> v.val;\n\
    \        return is;\n    }\n    operator T() const {\n        return val;\n  \
    \  }\n};\n"
  dependsOn: []
  isVerificationFile: false
  path: Algebra/Monoid/or_v.hpp
  requiredBy: []
  timestamp: '2026-11-29 12:06:01+08:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: Algebra/Monoid/or_v.hpp
layout: document
redirect_from:
- /library/Algebra/Monoid/or_v.hpp
- /library/Algebra/Monoid/or_v.hpp.html
title: Algebra/Monoid/or_v.hpp
---
