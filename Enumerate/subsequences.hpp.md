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
  bundledCode: "#line 2 \"Enumerate/subsequences.hpp\"\n\ntemplate<typename T>\nstruct\
    \ SubsequenceRange {\n    std::vector<T> arr;\n    struct Iterator {\n       \
    \ const std::vector<T> &arr;\n        std::vector<int> pos;\n        std::vector<T>\
    \ sub;\n        bool done = false;\n        const std::vector<T>& operator*()\
    \ const { return sub; }\n        Iterator& operator++() {\n            int i =\
    \ pos.empty() ? 0 : pos.back() + 1;\n            while (i == int(arr.size()) &&\
    \ !pos.empty()) {\n                i = pos.back() + 1;\n                pos.pop_back();\n\
    \                sub.pop_back();\n            }\n            if (i == int(arr.size()))\
    \ done = true;\n            else {\n                pos.push_back(i);\n      \
    \          sub.push_back(arr[i]);\n            }\n            return *this;\n\
    \        }\n        bool operator!=(std::default_sentinel_t) const { return !done;\
    \ }\n    };\n    Iterator begin() const { return {arr, {}, {}}; }\n    std::default_sentinel_t\
    \ end() const { return {}; }\n};\n\ntemplate<std::ranges::range R>\nauto subsequences(const\
    \ R &arr) {\n    using T = std::ranges::range_value_t<R>;\n    return SubsequenceRange<T>{std::vector<T>(std::begin(arr),\
    \ std::end(arr))};\n}\n"
  code: "#pragma once\n\ntemplate<typename T>\nstruct SubsequenceRange {\n    std::vector<T>\
    \ arr;\n    struct Iterator {\n        const std::vector<T> &arr;\n        std::vector<int>\
    \ pos;\n        std::vector<T> sub;\n        bool done = false;\n        const\
    \ std::vector<T>& operator*() const { return sub; }\n        Iterator& operator++()\
    \ {\n            int i = pos.empty() ? 0 : pos.back() + 1;\n            while\
    \ (i == int(arr.size()) && !pos.empty()) {\n                i = pos.back() + 1;\n\
    \                pos.pop_back();\n                sub.pop_back();\n          \
    \  }\n            if (i == int(arr.size())) done = true;\n            else {\n\
    \                pos.push_back(i);\n                sub.push_back(arr[i]);\n \
    \           }\n            return *this;\n        }\n        bool operator!=(std::default_sentinel_t)\
    \ const { return !done; }\n    };\n    Iterator begin() const { return {arr, {},\
    \ {}}; }\n    std::default_sentinel_t end() const { return {}; }\n};\n\ntemplate<std::ranges::range\
    \ R>\nauto subsequences(const R &arr) {\n    using T = std::ranges::range_value_t<R>;\n\
    \    return SubsequenceRange<T>{std::vector<T>(std::begin(arr), std::end(arr))};\n\
    }\n"
  dependsOn: []
  isVerificationFile: false
  path: Enumerate/subsequences.hpp
  requiredBy: []
  timestamp: '2026-12-11 20:13:49+08:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: Enumerate/subsequences.hpp
layout: document
redirect_from:
- /library/Enumerate/subsequences.hpp
- /library/Enumerate/subsequences.hpp.html
title: Enumerate/subsequences.hpp
---
