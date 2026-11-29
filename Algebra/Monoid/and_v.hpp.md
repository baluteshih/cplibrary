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
  bundledCode: "#line 2 \"Algebra/Monoid/and_v.hpp\"\n\ntemplate<typename T>\nstruct\
    \ and_v {\n    T val;\n    and_v(T _val = ~T(0)): val(_val) {}\n    and_v operator+(const\
    \ and_v &rhs) const {\n        return and_v(val & rhs.val);\n    }\n    friend\
    \ std::ostream& operator<<(std::ostream& os, const and_v &v) {\n        os <<\
    \ v.val;\n        return os;\n    }\n    friend std::istream& operator>>(std::istream&\
    \ is, and_v &v) {\n        is >> v.val;\n        return is;\n    }\n    operator\
    \ T() const {\n        return val;\n    }\n};\n"
  code: "#pragma once\n\ntemplate<typename T>\nstruct and_v {\n    T val;\n    and_v(T\
    \ _val = ~T(0)): val(_val) {}\n    and_v operator+(const and_v &rhs) const {\n\
    \        return and_v(val & rhs.val);\n    }\n    friend std::ostream& operator<<(std::ostream&\
    \ os, const and_v &v) {\n        os << v.val;\n        return os;\n    }\n   \
    \ friend std::istream& operator>>(std::istream& is, and_v &v) {\n        is >>\
    \ v.val;\n        return is;\n    }\n    operator T() const {\n        return\
    \ val;\n    }\n};\n"
  dependsOn: []
  isVerificationFile: false
  path: Algebra/Monoid/and_v.hpp
  requiredBy: []
  timestamp: '2026-11-29 12:06:01+08:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: Algebra/Monoid/and_v.hpp
layout: document
redirect_from:
- /library/Algebra/Monoid/and_v.hpp
- /library/Algebra/Monoid/and_v.hpp.html
title: Algebra/Monoid/and_v.hpp
---
