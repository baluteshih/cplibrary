---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Algebra/infinity.hpp
    title: Algebra/infinity.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: Enumerate/distinct_subsequences.hpp
    title: Enumerate/distinct_subsequences.hpp
  - icon: ':heavy_check_mark:'
    path: Sequence/longest_increasing_subsequence.hpp
    title: Sequence/longest_increasing_subsequence.hpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/1_library_checker/other/longest_increasing_subsequence.test.cpp
    title: test/1_library_checker/other/longest_increasing_subsequence.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Algebra/Monoid/max_v.hpp\"\n\n#line 2 \"Algebra/infinity.hpp\"\
    \n\ntemplate<typename T>\nstruct infinity_traits {\n    template<bool positive>\n\
    \    static constexpr T value() {\n        static_assert(std::numeric_limits<T>::is_specialized);\n\
    \        if constexpr (std::is_same_v<T, bool>)\n            return positive;\n\
    \        else if constexpr (std::numeric_limits<T>::has_infinity)\n          \
    \  return positive ? std::numeric_limits<T>::infinity() : -std::numeric_limits<T>::infinity();\n\
    \        else if constexpr (positive)\n            return std::numeric_limits<T>::max()\
    \ / 2;\n        else\n            return std::numeric_limits<T>::lowest() / 2;\n\
    \    }\n};\n\ntemplate<typename T>\nrequires requires { std::tuple_size<T>::value;\
    \ }\nstruct infinity_traits<T> {\n    template<bool positive>\n    static constexpr\
    \ T value() {\n        return []<std::size_t... I>(std::index_sequence<I...>)\
    \ {\n            return T{infinity_traits<std::tuple_element_t<I, T>>::template\
    \ value<positive>()...};\n        }(std::make_index_sequence<std::tuple_size_v<T>>{});\n\
    \    }\n};\n\ntemplate<typename T>\nconstexpr T negative_infinity() {\n    return\
    \ infinity_traits<T>::template value<false>();\n}\n\ntemplate<typename T>\nconstexpr\
    \ T positive_infinity() {\n    return infinity_traits<T>::template value<true>();\n\
    }\n#line 4 \"Algebra/Monoid/max_v.hpp\"\n\ntemplate<typename T, auto neginf =\
    \ negative_infinity<T>>\nstruct max_v {\n    T val;\n    max_v(T _val = [] {\n\
    \        if constexpr (std::is_invocable_v<decltype(neginf)>) return neginf();\n\
    \        else return T(neginf);\n    }()): val(_val) {}\n    max_v operator+(const\
    \ max_v &rhs) const {\n        return max_v(std::max(val, rhs.val));\n    }\n\
    \    friend std::ostream& operator<<(std::ostream& os, const max_v &v) {\n   \
    \     os << v.val;\n        return os;\n    }\n    friend std::istream& operator>>(std::istream&\
    \ is, max_v &v) {\n        is >> v.val;\n        return is;\n    }\n};\n"
  code: "#pragma once\n\n#include \"Algebra/infinity.hpp\"\n\ntemplate<typename T,\
    \ auto neginf = negative_infinity<T>>\nstruct max_v {\n    T val;\n    max_v(T\
    \ _val = [] {\n        if constexpr (std::is_invocable_v<decltype(neginf)>) return\
    \ neginf();\n        else return T(neginf);\n    }()): val(_val) {}\n    max_v\
    \ operator+(const max_v &rhs) const {\n        return max_v(std::max(val, rhs.val));\n\
    \    }\n    friend std::ostream& operator<<(std::ostream& os, const max_v &v)\
    \ {\n        os << v.val;\n        return os;\n    }\n    friend std::istream&\
    \ operator>>(std::istream& is, max_v &v) {\n        is >> v.val;\n        return\
    \ is;\n    }\n};\n"
  dependsOn:
  - Algebra/infinity.hpp
  isVerificationFile: false
  path: Algebra/Monoid/max_v.hpp
  requiredBy:
  - Enumerate/distinct_subsequences.hpp
  - Sequence/longest_increasing_subsequence.hpp
  timestamp: '2026-12-17 01:10:42+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/1_library_checker/other/longest_increasing_subsequence.test.cpp
documentation_of: Algebra/Monoid/max_v.hpp
layout: document
redirect_from:
- /library/Algebra/Monoid/max_v.hpp
- /library/Algebra/Monoid/max_v.hpp.html
title: Algebra/Monoid/max_v.hpp
---
