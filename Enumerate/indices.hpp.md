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
  bundledCode: "#line 2 \"Enumerate/indices.hpp\"\n\ntemplate<std::size_t K>\nstruct\
    \ IndicesRange {\n    using Index = std::array<int, K>;\n    Index shape;\n  \
    \  struct Iterator {\n        Index shape, cur;\n        bool done;\n        constexpr\
    \ const Index& operator*() const { return cur; }\n        constexpr Iterator&\
    \ operator++() {\n            for (int i = int(K) - 1; i >= 0; --i) {\n      \
    \          if (++cur[i] < shape[i]) return *this;\n                cur[i] = 0;\n\
    \            }\n            done = true;\n            return *this;\n        }\n\
    \        constexpr bool operator!=(std::default_sentinel_t) const { return !done;\
    \ }\n    };\n    constexpr Iterator begin() const {\n        return {shape, {},\
    \ std::ranges::find(shape, 0) != shape.end()};\n    }\n    constexpr std::default_sentinel_t\
    \ end() const { return {}; }\n};\n\ntemplate<std::integral... Args>\nconstexpr\
    \ auto indices(Args... args) {\n    assert(((0 <= args && args <= INT_MAX) &&\
    \ ...));\n    return IndicesRange<sizeof...(Args)>{{int(args)...}};\n}\n\ntemplate<std::size_t\
    \ K>\nconstexpr auto indices(const std::array<int, K> &shape) {\n    assert(std::ranges::all_of(shape,\
    \ [](int n) { return n >= 0; }));\n    return IndicesRange<K>{shape};\n}\n"
  code: "#pragma once\n\ntemplate<std::size_t K>\nstruct IndicesRange {\n    using\
    \ Index = std::array<int, K>;\n    Index shape;\n    struct Iterator {\n     \
    \   Index shape, cur;\n        bool done;\n        constexpr const Index& operator*()\
    \ const { return cur; }\n        constexpr Iterator& operator++() {\n        \
    \    for (int i = int(K) - 1; i >= 0; --i) {\n                if (++cur[i] < shape[i])\
    \ return *this;\n                cur[i] = 0;\n            }\n            done\
    \ = true;\n            return *this;\n        }\n        constexpr bool operator!=(std::default_sentinel_t)\
    \ const { return !done; }\n    };\n    constexpr Iterator begin() const {\n  \
    \      return {shape, {}, std::ranges::find(shape, 0) != shape.end()};\n    }\n\
    \    constexpr std::default_sentinel_t end() const { return {}; }\n};\n\ntemplate<std::integral...\
    \ Args>\nconstexpr auto indices(Args... args) {\n    assert(((0 <= args && args\
    \ <= INT_MAX) && ...));\n    return IndicesRange<sizeof...(Args)>{{int(args)...}};\n\
    }\n\ntemplate<std::size_t K>\nconstexpr auto indices(const std::array<int, K>\
    \ &shape) {\n    assert(std::ranges::all_of(shape, [](int n) { return n >= 0;\
    \ }));\n    return IndicesRange<K>{shape};\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: Enumerate/indices.hpp
  requiredBy: []
  timestamp: '2026-12-11 20:55:43+08:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: Enumerate/indices.hpp
layout: document
redirect_from:
- /library/Enumerate/indices.hpp
- /library/Enumerate/indices.hpp.html
title: Enumerate/indices.hpp
---
