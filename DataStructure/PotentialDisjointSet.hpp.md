---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Algebra/Monoid/concept.hpp
    title: Algebra/Monoid/concept.hpp
  - icon: ':heavy_check_mark:'
    path: Algebra/ValidOperation.hpp
    title: Algebra/ValidOperation.hpp
  - icon: ':heavy_check_mark:'
    path: DataStructure/DisjointSet.hpp
    title: Disjoint Set Union (DSU)
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/1_library_checker/data_structure/unionfind_with_potential.test.cpp
    title: test/1_library_checker/data_structure/unionfind_with_potential.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/1_library_checker/data_structure/unionfind_with_potential_non_commutative_group.test.cpp
    title: test/1_library_checker/data_structure/unionfind_with_potential_non_commutative_group.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"DataStructure/PotentialDisjointSet.hpp\"\n\n#line 2 \"DataStructure/DisjointSet.hpp\"\
    \n\n#line 2 \"Algebra/Monoid/concept.hpp\"\n\n#line 2 \"Algebra/ValidOperation.hpp\"\
    \n\ntemplate <typename A, typename B>\nconcept Addable = !std::is_void_v<A> &&\
    \ !std::is_void_v<B> && requires(A a, B b) { a + b; };\n\ntemplate <typename A,\
    \ typename B>\nconcept Subtractable = !std::is_void_v<A> && !std::is_void_v<B>\
    \ && requires(A a, B b) { a - b; };\n\ntemplate <typename A, typename B>\nconcept\
    \ Multiplicable = !std::is_void_v<A> && !std::is_void_v<B> && requires(A a, B\
    \ b) { a * b; };\n\ntemplate <typename A, typename B>\nconcept AssignAddable =\
    \ !std::is_void_v<A> && !std::is_void_v<B> && requires(A a, B b) { a += b; };\n\
    \ntemplate <typename A, typename B>\nconcept AssignSubtractable = !std::is_void_v<A>\
    \ && !std::is_void_v<B> && requires(A a, B b) { a -= b; };\n#line 4 \"Algebra/Monoid/concept.hpp\"\
    \n\ntemplate<typename T>\nconcept isMonoid = Addable<T, T> && std::default_initializable<T>;\n\
    \ntemplate<typename T>\nconcept isCommutativeMonoid = isMonoid<T>;\n#line 4 \"\
    DataStructure/DisjointSet.hpp\"\n\ntemplate<typename T = void, bool undo_tag =\
    \ false>\nclass DisjointSet {\nprotected:\n    static constexpr bool hasT = isCommutativeMonoid<T>;\n\
    \    int n;\n    std::vector<int> boss, sz;\n    struct Empty {};\n    [[no_unique_address]]\
    \ std::conditional_t<hasT, std::vector<T>, Empty> data;\n    [[no_unique_address]]\
    \ std::conditional_t<undo_tag, std::vector<std::pair<int*, int>>, Empty> cache;\n\
    \    [[no_unique_address]] std::conditional_t<undo_tag && hasT, std::vector<std::pair<T*,\
    \ T>>, Empty> data_cache;\npublic:\n    DisjointSet(int n_): n(n_), boss(n), sz(n,\
    \ 1) {\n        std::iota(boss.begin(), boss.end(), 0);\n        if constexpr\
    \ (hasT) data.resize(n);\n    }\n    DisjointSet(const std::ranges::range auto\
    \ &data_) requires (hasT) : n(data_.size()), boss(n), sz(n, 1), data(data_) {\n\
    \        std::iota(boss.begin(), boss.end(), 0);\n    }\n    virtual int leader(int\
    \ u) {\n        if (boss[u] == u) return u;\n        if constexpr (undo_tag) return\
    \ leader(boss[u]);\n        else return boss[u] = leader(boss[u]);\n    }\n  \
    \  int size(int u) {\n        return sz[leader(u)];\n    }\n    bool same(int\
    \ u, int v) {\n        return leader(u) == leader(v);\n    }\n    bool merge(int\
    \ u, int v, bool force = false) {\n        u = leader(u), v = leader(v);\n   \
    \     if (u == v) return false;\n        if (sz[u] < sz[v] && !force) std::swap(u,\
    \ v);\n        if constexpr (undo_tag) {\n            cache.emplace_back(&boss[v],\
    \ boss[v]); \n            cache.emplace_back(&sz[u], sz[u]); \n            if\
    \ constexpr (hasT)\n                data_cache.emplace_back(&data[u], data[u]);\n\
    \        }\n        boss[v] = u;\n        sz[u] += sz[v];\n        if constexpr\
    \ (hasT) {\n            data[u] = data[u] + data[v]; \n        }\n        return\
    \ true;\n    }\n    size_t version() requires (undo_tag && !hasT) {\n        return\
    \ cache.size();\n    }\n    std::pair<size_t, size_t> version() requires (undo_tag\
    \ && hasT) {\n        return std::make_pair(cache.size(), data_cache.size());\n\
    \    }\n    void undo(auto req_version) requires (undo_tag) {\n        while (version()\
    \ != req_version) {\n            if constexpr (!hasT) {\n                *cache.back().first\
    \ = cache.back().second;\n                cache.pop_back();\n            }\n \
    \           else {\n                if (cache.size() > req_version.first) {\n\
    \                    *cache.back().first = cache.back().second;\n            \
    \        cache.pop_back();\n                }\n                else {\n      \
    \              *data_cache.back().first = data_cache.back().second;\n        \
    \            data_cache.pop_back();\n                }\n            }\n      \
    \  }\n    }\n    auto& getdata(int u) requires (hasT) {\n        return data[leader(u)];\n\
    \    }\n    void data_transform(int u, auto func) requires (hasT) {\n        auto\
    \ &cur = getdata(u);\n        if constexpr (undo_tag)\n            data_cache.emplace_back(&cur,\
    \ cur);\n        func(cur);\n    }\n    std::vector<std::vector<int>> groups()\
    \ {\n        std::vector<std::vector<int>> result(n);\n        for (int i = 0;\
    \ i < n; ++i)\n            result[leader(i)].push_back(i);\n        result.erase(remove_if(result.begin(),\
    \ result.end(), [](auto &g) { return g.empty(); }), result.end());\n        return\
    \ result;\n    }\n};\n#line 4 \"DataStructure/PotentialDisjointSet.hpp\"\n\ntemplate<typename\
    \ P, typename T = void>\nclass PotentialDisjointSet : public DisjointSet<T> {\n\
    \    using Super = DisjointSet<T>;\n    std::vector<P> potential;\npublic:\n \
    \   PotentialDisjointSet(int n_): Super(n_), potential(this->n) {}\n    PotentialDisjointSet(const\
    \ std::vector<T> &data_) requires (Super::hasT) : Super(data_), potential(this->n)\
    \ {}\n    int leader(int u) override {\n        if (this->boss[u] == u) return\
    \ u;\n        int org = this->boss[u];\n        int res = leader(org);\n     \
    \   this->boss[u] = res;\n        potential[u] = potential[u] + potential[org];\n\
    \        return res;\n    }\n    // p[u] - p[v] = pot\n    bool merge(int u, int\
    \ v, P pot, bool force = false) {\n        int ru = leader(u);\n        int rv\
    \ = leader(v);\n        if (ru == rv) return false;\n        if (this->sz[ru]\
    \ < this->sz[rv] && !force) { \n            std::swap(ru, rv);\n            std::swap(u,\
    \ v);\n            pot = P() - pot;\n        }\n        this->boss[rv] = ru;\n\
    \        this->sz[ru] += this->sz[rv];\n        if constexpr (Super::hasT) {\n\
    \            this->data[ru] = this->data[ru] + this->data[rv]; \n        }\n \
    \       potential[rv] = P() - potential[v] - pot + potential[u]; \n        return\
    \ true;\n    }\n    // return p[u] - p[v]\n    P diff(int u, int v) {\n      \
    \  assert(this->same(u, v));\n        return potential[u] - potential[v];\n  \
    \  }\n};\n"
  code: "#pragma once\n\n#include \"DataStructure/DisjointSet.hpp\"\n\ntemplate<typename\
    \ P, typename T = void>\nclass PotentialDisjointSet : public DisjointSet<T> {\n\
    \    using Super = DisjointSet<T>;\n    std::vector<P> potential;\npublic:\n \
    \   PotentialDisjointSet(int n_): Super(n_), potential(this->n) {}\n    PotentialDisjointSet(const\
    \ std::vector<T> &data_) requires (Super::hasT) : Super(data_), potential(this->n)\
    \ {}\n    int leader(int u) override {\n        if (this->boss[u] == u) return\
    \ u;\n        int org = this->boss[u];\n        int res = leader(org);\n     \
    \   this->boss[u] = res;\n        potential[u] = potential[u] + potential[org];\n\
    \        return res;\n    }\n    // p[u] - p[v] = pot\n    bool merge(int u, int\
    \ v, P pot, bool force = false) {\n        int ru = leader(u);\n        int rv\
    \ = leader(v);\n        if (ru == rv) return false;\n        if (this->sz[ru]\
    \ < this->sz[rv] && !force) { \n            std::swap(ru, rv);\n            std::swap(u,\
    \ v);\n            pot = P() - pot;\n        }\n        this->boss[rv] = ru;\n\
    \        this->sz[ru] += this->sz[rv];\n        if constexpr (Super::hasT) {\n\
    \            this->data[ru] = this->data[ru] + this->data[rv]; \n        }\n \
    \       potential[rv] = P() - potential[v] - pot + potential[u]; \n        return\
    \ true;\n    }\n    // return p[u] - p[v]\n    P diff(int u, int v) {\n      \
    \  assert(this->same(u, v));\n        return potential[u] - potential[v];\n  \
    \  }\n};\n"
  dependsOn:
  - DataStructure/DisjointSet.hpp
  - Algebra/Monoid/concept.hpp
  - Algebra/ValidOperation.hpp
  isVerificationFile: false
  path: DataStructure/PotentialDisjointSet.hpp
  requiredBy: []
  timestamp: '2026-11-07 14:46:12+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/1_library_checker/data_structure/unionfind_with_potential.test.cpp
  - test/1_library_checker/data_structure/unionfind_with_potential_non_commutative_group.test.cpp
documentation_of: DataStructure/PotentialDisjointSet.hpp
layout: document
title: Potential Disjoint Set
---

An extension of Disjoint Set Union (DSU) that maintains potential (weight) differences between elements.

## Template Parameters

```cpp
template<typename P, typename T = void>
class PotentialDisjointSet;
```

* `P`: The type of potential values. Must support `operator+`, `operator-`, and default constructor `P()` as the zero value.
* `T`: The type of additional data stored in each set (passed to `DisjointSet`).

---

## Constructor

```cpp
PotentialDisjointSet(int n);
```

* $O(N)$ time

Constructs a Potential Disjoint Set with `n` elements, each in its own set with potential $0$.

---

## leader

```cpp
int leader(int u);
```

* Amortized $O(\alpha(N))$ time

Returns the representative of the set containing `u`, performing path compression and potential updates.

---

## merge

```cpp
bool merge(int u, int v, P pot, bool force = false);
```

* `pot`: The desired potential difference $p[u] - p[v] = pot$.
* `force`: If `true`, does not perform union-by-size (use with caution).
* Amortized $O(\alpha(N))$ time

Merges the sets containing `u` and `v` such that $p[u] - p[v] = pot$. Returns `false` if `u` and `v` are already in the same set.

---

## diff

```cpp
P diff(int u, int v);
```

* Amortized $O(\alpha(N))$ time

Returns the potential difference $p[u] - p[v]$. Requires `u` and `v` to be in the same set.

---

## Other Methods

Inherits methods like `same(u, v)` and `size(u)` from `DisjointSet`.
