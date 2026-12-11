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
  bundledCode: "#line 2 \"Enumerate/permutations.hpp\"\n\ntemplate<typename T>\nstruct\
    \ PermutationRange {\n    std::vector<T> arr;\n    struct Iterator {\n       \
    \ std::vector<T> p;\n        bool done = false;\n        const std::vector<T>&\
    \ operator*() const { return p; }\n        Iterator& operator++() {\n        \
    \    done = !std::next_permutation(p.begin(), p.end());\n            return *this;\n\
    \        }\n        bool operator!=(std::default_sentinel_t) const { return !done;\
    \ }\n    };\n    Iterator begin() const { return {arr}; }\n    std::default_sentinel_t\
    \ end() const { return {}; }\n};\n\ninline auto permutations(int l, int r) {\n\
    \    assert(l <= r);\n    std::vector<int> p(r - l);\n    std::iota(p.begin(),\
    \ p.end(), l);\n    return PermutationRange<int>{std::move(p)};\n}\n\ninline auto\
    \ permutations(int n) {\n    return permutations(0, n);\n}\n\ntemplate<std::ranges::range\
    \ R>\nauto permutations(const R &arr) {\n    using T = std::ranges::range_value_t<R>;\n\
    \    std::vector<T> p(std::begin(arr), std::end(arr));\n    std::sort(p.begin(),\
    \ p.end());\n    return PermutationRange<T>{std::move(p)};\n}\n"
  code: "#pragma once\n\ntemplate<typename T>\nstruct PermutationRange {\n    std::vector<T>\
    \ arr;\n    struct Iterator {\n        std::vector<T> p;\n        bool done =\
    \ false;\n        const std::vector<T>& operator*() const { return p; }\n    \
    \    Iterator& operator++() {\n            done = !std::next_permutation(p.begin(),\
    \ p.end());\n            return *this;\n        }\n        bool operator!=(std::default_sentinel_t)\
    \ const { return !done; }\n    };\n    Iterator begin() const { return {arr};\
    \ }\n    std::default_sentinel_t end() const { return {}; }\n};\n\ninline auto\
    \ permutations(int l, int r) {\n    assert(l <= r);\n    std::vector<int> p(r\
    \ - l);\n    std::iota(p.begin(), p.end(), l);\n    return PermutationRange<int>{std::move(p)};\n\
    }\n\ninline auto permutations(int n) {\n    return permutations(0, n);\n}\n\n\
    template<std::ranges::range R>\nauto permutations(const R &arr) {\n    using T\
    \ = std::ranges::range_value_t<R>;\n    std::vector<T> p(std::begin(arr), std::end(arr));\n\
    \    std::sort(p.begin(), p.end());\n    return PermutationRange<T>{std::move(p)};\n\
    }\n"
  dependsOn: []
  isVerificationFile: false
  path: Enumerate/permutations.hpp
  requiredBy: []
  timestamp: '2026-12-11 20:27:57+08:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: Enumerate/permutations.hpp
layout: document
redirect_from:
- /library/Enumerate/permutations.hpp
- /library/Enumerate/permutations.hpp.html
title: Enumerate/permutations.hpp
---
