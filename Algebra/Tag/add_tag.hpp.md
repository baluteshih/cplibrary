---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: Algebra/Acted_Monoid/min_v-add.hpp
    title: Algebra/Acted_Monoid/min_v-add.hpp
  - icon: ':heavy_check_mark:'
    path: Algebra/Acted_Monoid/sum_and_size-add.hpp
    title: Algebra/Acted_Monoid/sum_and_size-add.hpp
  - icon: ':heavy_check_mark:'
    path: Algebra/Acted_Monoid/sum_v-add.hpp
    title: Algebra/Acted_Monoid/sum_v-add.hpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/1_library_checker/data_structure/range_add_range_min_sqrt.test.cpp
    title: test/1_library_checker/data_structure/range_add_range_min_sqrt.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/1_library_checker/data_structure/range_add_range_min_zkw.test.cpp
    title: test/1_library_checker/data_structure/range_add_range_min_zkw.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/1_library_checker/data_structure/range_add_range_min_zkw2.test.cpp
    title: test/1_library_checker/data_structure/range_add_range_min_zkw2.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/1_library_checker/tree/dynamic_tree_subtree_add_subtree_sum.test.cpp
    title: test/1_library_checker/tree/dynamic_tree_subtree_add_subtree_sum.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Algebra/Tag/add_tag.hpp\"\n\ntemplate<typename T>\nstruct\
    \ add_tag {\n    T a;\n    add_tag(T _a = 0): a(_a) {}\n    add_tag& operator+=(const\
    \ add_tag &rhs) {\n        a += rhs.a;\n        return *this;\n    }\n    add_tag\
    \ operator-() const {\n        return add_tag(-a);\n    }\n    friend std::ostream&\
    \ operator<<(std::ostream& os, const add_tag &v) {\n        os << v.a;\n     \
    \   return os;\n    }\n};\n"
  code: "#pragma once\n\ntemplate<typename T>\nstruct add_tag {\n    T a;\n    add_tag(T\
    \ _a = 0): a(_a) {}\n    add_tag& operator+=(const add_tag &rhs) {\n        a\
    \ += rhs.a;\n        return *this;\n    }\n    add_tag operator-() const {\n \
    \       return add_tag(-a);\n    }\n    friend std::ostream& operator<<(std::ostream&\
    \ os, const add_tag &v) {\n        os << v.a;\n        return os;\n    }\n};\n"
  dependsOn: []
  isVerificationFile: false
  path: Algebra/Tag/add_tag.hpp
  requiredBy:
  - Algebra/Acted_Monoid/sum_and_size-add.hpp
  - Algebra/Acted_Monoid/min_v-add.hpp
  - Algebra/Acted_Monoid/sum_v-add.hpp
  timestamp: '2026-11-02 10:56:38+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/1_library_checker/tree/dynamic_tree_subtree_add_subtree_sum.test.cpp
  - test/1_library_checker/data_structure/range_add_range_min_sqrt.test.cpp
  - test/1_library_checker/data_structure/range_add_range_min_zkw.test.cpp
  - test/1_library_checker/data_structure/range_add_range_min_zkw2.test.cpp
documentation_of: Algebra/Tag/add_tag.hpp
layout: document
redirect_from:
- /library/Algebra/Tag/add_tag.hpp
- /library/Algebra/Tag/add_tag.hpp.html
title: Algebra/Tag/add_tag.hpp
---
