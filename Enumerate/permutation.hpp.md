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
  bundledCode: "#line 2 \"Enumerate/permutation.hpp\"\n\ntemplate<typename T>\nstruct\
    \ PermutationRange {\n    std::vector<T> arr;\n    struct Iterator {\n       \
    \ std::vector<T> p;\n        bool done = false;\n        const std::vector<T>&\
    \ operator*() const { return p; }\n        Iterator& operator++() {\n        \
    \    done = !std::next_permutation(p.begin(), p.end());\n            return *this;\n\
    \        }\n        bool operator!=(std::default_sentinel_t) const { return !done;\
    \ }\n    };\n    Iterator begin() const { return {arr}; }\n    std::default_sentinel_t\
    \ end() const { return {}; }\n};\n\ninline auto permutation(int l, int r) {\n\
    \    assert(l <= r);\n    std::vector<int> p(r - l);\n    std::iota(p.begin(),\
    \ p.end(), l);\n    return PermutationRange<int>{std::move(p)};\n}\n\ninline auto\
    \ permutation(int n) {\n    return permutation(0, n);\n}\n\ntemplate<std::ranges::range\
    \ R>\nauto permutation(const R &arr) {\n    using T = std::ranges::range_value_t<R>;\n\
    \    std::vector<T> p(std::begin(arr), std::end(arr));\n    std::sort(p.begin(),\
    \ p.end());\n    return PermutationRange<T>{std::move(p)};\n}\n"
  code: "#pragma once\n\ntemplate<typename T>\nstruct PermutationRange {\n    std::vector<T>\
    \ arr;\n    struct Iterator {\n        std::vector<T> p;\n        bool done =\
    \ false;\n        const std::vector<T>& operator*() const { return p; }\n    \
    \    Iterator& operator++() {\n            done = !std::next_permutation(p.begin(),\
    \ p.end());\n            return *this;\n        }\n        bool operator!=(std::default_sentinel_t)\
    \ const { return !done; }\n    };\n    Iterator begin() const { return {arr};\
    \ }\n    std::default_sentinel_t end() const { return {}; }\n};\n\ninline auto\
    \ permutation(int l, int r) {\n    assert(l <= r);\n    std::vector<int> p(r -\
    \ l);\n    std::iota(p.begin(), p.end(), l);\n    return PermutationRange<int>{std::move(p)};\n\
    }\n\ninline auto permutation(int n) {\n    return permutation(0, n);\n}\n\ntemplate<std::ranges::range\
    \ R>\nauto permutation(const R &arr) {\n    using T = std::ranges::range_value_t<R>;\n\
    \    std::vector<T> p(std::begin(arr), std::end(arr));\n    std::sort(p.begin(),\
    \ p.end());\n    return PermutationRange<T>{std::move(p)};\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: Enumerate/permutation.hpp
  requiredBy: []
  timestamp: '2026-12-11 17:19:16+08:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: Enumerate/permutation.hpp
layout: document
redirect_from:
- /library/Enumerate/permutation.hpp
- /library/Enumerate/permutation.hpp.html
title: Enumerate/permutation.hpp
---
