---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Algebra/infinity.hpp
    title: Algebra/infinity.hpp
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: Algebra/Acted_Monoid/min_v-add.hpp
    title: Algebra/Acted_Monoid/min_v-add.hpp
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
    path: test/1_library_checker/data_structure/static_rmq.test.cpp
    title: test/1_library_checker/data_structure/static_rmq.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/1_library_checker/data_structure/static_rmq_zkw.test.cpp
    title: test/1_library_checker/data_structure/static_rmq_zkw.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Algebra/Monoid/min_v.hpp\"\n\n#line 2 \"Algebra/infinity.hpp\"\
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
    }\n#line 4 \"Algebra/Monoid/min_v.hpp\"\n\ntemplate<typename T, auto inf = positive_infinity<T>>\n\
    struct min_v {\n    T val;\n    min_v(T _val = [] {\n        if constexpr (std::is_invocable_v<decltype(inf)>)\
    \ return inf();\n        else return T(inf);\n    }()): val(_val) {}\n    min_v\
    \ operator+(const min_v &rhs) const {\n        return min_v(std::min(val, rhs.val));\n\
    \    }\n    friend std::ostream& operator<<(std::ostream& os, const min_v &v)\
    \ {\n        os << v.val;\n        return os;\n    }\n    friend std::istream&\
    \ operator>>(std::istream& is, min_v &v) {\n        is >> v.val;\n        return\
    \ is;\n    }\n};\n"
  code: "#pragma once\n\n#include \"Algebra/infinity.hpp\"\n\ntemplate<typename T,\
    \ auto inf = positive_infinity<T>>\nstruct min_v {\n    T val;\n    min_v(T _val\
    \ = [] {\n        if constexpr (std::is_invocable_v<decltype(inf)>) return inf();\n\
    \        else return T(inf);\n    }()): val(_val) {}\n    min_v operator+(const\
    \ min_v &rhs) const {\n        return min_v(std::min(val, rhs.val));\n    }\n\
    \    friend std::ostream& operator<<(std::ostream& os, const min_v &v) {\n   \
    \     os << v.val;\n        return os;\n    }\n    friend std::istream& operator>>(std::istream&\
    \ is, min_v &v) {\n        is >> v.val;\n        return is;\n    }\n};\n"
  dependsOn:
  - Algebra/infinity.hpp
  isVerificationFile: false
  path: Algebra/Monoid/min_v.hpp
  requiredBy:
  - Algebra/Acted_Monoid/min_v-add.hpp
  timestamp: '2026-12-17 01:10:42+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/1_library_checker/data_structure/range_add_range_min_sqrt.test.cpp
  - test/1_library_checker/data_structure/static_rmq_zkw.test.cpp
  - test/1_library_checker/data_structure/static_rmq.test.cpp
  - test/1_library_checker/data_structure/range_add_range_min_zkw.test.cpp
  - test/1_library_checker/data_structure/range_add_range_min_zkw2.test.cpp
documentation_of: Algebra/Monoid/min_v.hpp
layout: document
redirect_from:
- /library/Algebra/Monoid/min_v.hpp
- /library/Algebra/Monoid/min_v.hpp.html
title: Algebra/Monoid/min_v.hpp
---
