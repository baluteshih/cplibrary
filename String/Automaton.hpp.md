---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: String/Trie.hpp
    title: Trie
  - icon: ':heavy_check_mark:'
    path: String/XorTrie.hpp
    title: XOR Trie
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/0_custom/Automaton.test.cpp
    title: test/0_custom/Automaton.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/0_custom/Trie.test.cpp
    title: test/0_custom/Trie.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/0_custom/XorTrie.test.cpp
    title: test/0_custom/XorTrie.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/1_library_checker/data_structure/set_xor_min.test.cpp
    title: test/1_library_checker/data_structure/set_xor_min.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"String/Automaton.hpp\"\n\nnamespace trans {\nnamespace detail\
    \ {\n\ntemplate<typename T, int First, int N>\nstruct Range {\n    using symbol_type\
    \ = T;\n    static constexpr int size = N;\n    static int index(T c) { return\
    \ First <= c && c < First + N ? c - First : -1; }\n    static T symbol(int i)\
    \ { return static_cast<T>(First + i); }\n};\n\ntemplate<std::size_t N>\nstruct\
    \ FixedString {\n    char data[N];\n    constexpr FixedString(const char (&s)[N])\
    \ { std::copy_n(s, N, data); }\n};\n\ntemplate<FixedString S>\nstruct Alphabet\
    \ {\n    using symbol_type = char;\n    static constexpr int size = sizeof(S.data)\
    \ - 1;\n    static constexpr auto table = [] {\n        std::array<int, 256> pos;\n\
    \        pos.fill(-1);\n        for (int i = 0; i < size; ++i) pos[static_cast<unsigned\
    \ char>(S.data[i])] = i;\n        return pos;\n    }();\n    static_assert(std::ranges::count(table,\
    \ -1) == 256 - size, \"Duplicate symbol in trans::Chars\");\n    static int index(char\
    \ c) { return table[static_cast<unsigned char>(c)]; }\n    static char symbol(int\
    \ i) { return S.data[i]; }\n};\n\ntemplate<typename A>\nclass Dense {\n    static_assert(A::size\
    \ > 0);\n    std::array<int, A::size> to;\npublic:\n    using symbol_type = typename\
    \ A::symbol_type;\n    Dense() { to.fill(-1); }\n    int get(symbol_type c) const\
    \ {\n        int i = A::index(c);\n        return i == -1 ? -1 : to[i];\n    }\n\
    \    void set(symbol_type c, int v) {\n        int i = A::index(c);\n        assert(i\
    \ != -1 && v >= -1);\n        to[i] = v;\n    }\n    auto edges() const {\n  \
    \      return std::views::iota(0, A::size)\n             | std::views::filter([this](int\
    \ i) { return to[i] != -1; })\n             | std::views::transform([this](int\
    \ i) { return std::pair(A::symbol(i), to[i]); });\n    }\n};\n\n} // namespace\
    \ detail\n\nusing Lowercase = detail::Dense<detail::Range<char, 'a', 26>>;\nusing\
    \ Uppercase = detail::Dense<detail::Range<char, 'A', 26>>;\nusing Digits = detail::Dense<detail::Range<char,\
    \ '0', 10>>;\nusing Byte = detail::Dense<detail::Range<unsigned char, 0, 256>>;\n\
    template<int N> using Ints = detail::Dense<detail::Range<int, 0, N>>;\ntemplate<detail::FixedString\
    \ S> using Chars = detail::Dense<detail::Alphabet<S>>;\n\ntemplate<typename T,\
    \ typename Hasher = std::hash<T>>\nclass Hash {\n    std::unordered_map<T, int,\
    \ Hasher> to;\npublic:\n    using symbol_type = T;\n    int get(const T &c) const\
    \ {\n        auto it = to.find(c);\n        return it == to.end() ? -1 : it->second;\n\
    \    }\n    void set(const T &c, int v) {\n        assert(v >= -1);\n        if\
    \ (v == -1) to.erase(c);\n        else to.insert_or_assign(c, v);\n    }\n   \
    \ auto edges() const { return std::views::all(to); }\n};\n\n} // namespace trans\n\
    \n// State IDs stay valid across growth. References and edge views may be invalidated.\n\
    template<typename Transition = trans::Lowercase, typename State = void>\nclass\
    \ Automaton {\n    struct Empty {};\n    struct Node {\n        Transition out;\n\
    \        [[no_unique_address]] std::conditional_t<std::is_void_v<State>, Empty,\
    \ State> data{};\n    };\n    std::vector<Node> nodes;\n\npublic:\n    using symbol_type\
    \ = typename Transition::symbol_type;\n    int size() const { return static_cast<int>(nodes.size());\
    \ }\n    void reserve(int n) {\n        assert(n >= 0);\n        nodes.reserve(n);\n\
    \    }\n    auto& operator[](int u) requires (!std::is_void_v<State>) { return\
    \ nodes[u].data; }\n    const auto& operator[](int u) const requires (!std::is_void_v<State>)\
    \ { return nodes[u].data; }\n\n    // Only explicit transitions, with -1 for a\
    \ missing edge.\n    int next(int u, const symbol_type &c) const {\n        assert(0\
    \ <= u && u < size());\n        return nodes[u].out.get(c);\n    }\n    decltype(auto)\
    \ edges(int u) const {\n        assert(0 <= u && u < size());\n        return\
    \ nodes[u].out.edges();\n    }\n\nprotected:\n    explicit Automaton(int n = 1)\
    \ { reset(n); }\n    void reset(int n = 1) {\n        assert(n >= 0);\n      \
    \  nodes.clear();\n        nodes.resize(n);\n    }\n    int new_state() {\n  \
    \      int v = size();\n        assert(v < std::numeric_limits<int>::max());\n\
    \        nodes.emplace_back();\n        return v;\n    }\n    // Copy the payload\
    \ and outgoing edges, keeping their destination IDs.\n    int clone_state(int\
    \ u) requires std::is_copy_constructible_v<Node> {\n        int v = size();\n\
    \        assert(0 <= u && u < v && v < std::numeric_limits<int>::max());\n   \
    \     nodes.push_back(nodes[u]);\n        return v;\n    }\n    void set_next(int\
    \ u, const symbol_type &c, int v) {\n        assert(0 <= u && u < size() && -1\
    \ <= v && v < size());\n        nodes[u].out.set(c, v);\n    }\n    // Copy c\
    \ before growing nodes in case it comes from a state's payload.\n    int ensure(int\
    \ u, symbol_type c) {\n        int v = next(u, c);\n        if (v == -1) {\n \
    \           v = new_state();\n            set_next(u, c, v);\n        }\n    \
    \    return v;\n    }\n};\n"
  code: "#pragma once\n\nnamespace trans {\nnamespace detail {\n\ntemplate<typename\
    \ T, int First, int N>\nstruct Range {\n    using symbol_type = T;\n    static\
    \ constexpr int size = N;\n    static int index(T c) { return First <= c && c\
    \ < First + N ? c - First : -1; }\n    static T symbol(int i) { return static_cast<T>(First\
    \ + i); }\n};\n\ntemplate<std::size_t N>\nstruct FixedString {\n    char data[N];\n\
    \    constexpr FixedString(const char (&s)[N]) { std::copy_n(s, N, data); }\n\
    };\n\ntemplate<FixedString S>\nstruct Alphabet {\n    using symbol_type = char;\n\
    \    static constexpr int size = sizeof(S.data) - 1;\n    static constexpr auto\
    \ table = [] {\n        std::array<int, 256> pos;\n        pos.fill(-1);\n   \
    \     for (int i = 0; i < size; ++i) pos[static_cast<unsigned char>(S.data[i])]\
    \ = i;\n        return pos;\n    }();\n    static_assert(std::ranges::count(table,\
    \ -1) == 256 - size, \"Duplicate symbol in trans::Chars\");\n    static int index(char\
    \ c) { return table[static_cast<unsigned char>(c)]; }\n    static char symbol(int\
    \ i) { return S.data[i]; }\n};\n\ntemplate<typename A>\nclass Dense {\n    static_assert(A::size\
    \ > 0);\n    std::array<int, A::size> to;\npublic:\n    using symbol_type = typename\
    \ A::symbol_type;\n    Dense() { to.fill(-1); }\n    int get(symbol_type c) const\
    \ {\n        int i = A::index(c);\n        return i == -1 ? -1 : to[i];\n    }\n\
    \    void set(symbol_type c, int v) {\n        int i = A::index(c);\n        assert(i\
    \ != -1 && v >= -1);\n        to[i] = v;\n    }\n    auto edges() const {\n  \
    \      return std::views::iota(0, A::size)\n             | std::views::filter([this](int\
    \ i) { return to[i] != -1; })\n             | std::views::transform([this](int\
    \ i) { return std::pair(A::symbol(i), to[i]); });\n    }\n};\n\n} // namespace\
    \ detail\n\nusing Lowercase = detail::Dense<detail::Range<char, 'a', 26>>;\nusing\
    \ Uppercase = detail::Dense<detail::Range<char, 'A', 26>>;\nusing Digits = detail::Dense<detail::Range<char,\
    \ '0', 10>>;\nusing Byte = detail::Dense<detail::Range<unsigned char, 0, 256>>;\n\
    template<int N> using Ints = detail::Dense<detail::Range<int, 0, N>>;\ntemplate<detail::FixedString\
    \ S> using Chars = detail::Dense<detail::Alphabet<S>>;\n\ntemplate<typename T,\
    \ typename Hasher = std::hash<T>>\nclass Hash {\n    std::unordered_map<T, int,\
    \ Hasher> to;\npublic:\n    using symbol_type = T;\n    int get(const T &c) const\
    \ {\n        auto it = to.find(c);\n        return it == to.end() ? -1 : it->second;\n\
    \    }\n    void set(const T &c, int v) {\n        assert(v >= -1);\n        if\
    \ (v == -1) to.erase(c);\n        else to.insert_or_assign(c, v);\n    }\n   \
    \ auto edges() const { return std::views::all(to); }\n};\n\n} // namespace trans\n\
    \n// State IDs stay valid across growth. References and edge views may be invalidated.\n\
    template<typename Transition = trans::Lowercase, typename State = void>\nclass\
    \ Automaton {\n    struct Empty {};\n    struct Node {\n        Transition out;\n\
    \        [[no_unique_address]] std::conditional_t<std::is_void_v<State>, Empty,\
    \ State> data{};\n    };\n    std::vector<Node> nodes;\n\npublic:\n    using symbol_type\
    \ = typename Transition::symbol_type;\n    int size() const { return static_cast<int>(nodes.size());\
    \ }\n    void reserve(int n) {\n        assert(n >= 0);\n        nodes.reserve(n);\n\
    \    }\n    auto& operator[](int u) requires (!std::is_void_v<State>) { return\
    \ nodes[u].data; }\n    const auto& operator[](int u) const requires (!std::is_void_v<State>)\
    \ { return nodes[u].data; }\n\n    // Only explicit transitions, with -1 for a\
    \ missing edge.\n    int next(int u, const symbol_type &c) const {\n        assert(0\
    \ <= u && u < size());\n        return nodes[u].out.get(c);\n    }\n    decltype(auto)\
    \ edges(int u) const {\n        assert(0 <= u && u < size());\n        return\
    \ nodes[u].out.edges();\n    }\n\nprotected:\n    explicit Automaton(int n = 1)\
    \ { reset(n); }\n    void reset(int n = 1) {\n        assert(n >= 0);\n      \
    \  nodes.clear();\n        nodes.resize(n);\n    }\n    int new_state() {\n  \
    \      int v = size();\n        assert(v < std::numeric_limits<int>::max());\n\
    \        nodes.emplace_back();\n        return v;\n    }\n    // Copy the payload\
    \ and outgoing edges, keeping their destination IDs.\n    int clone_state(int\
    \ u) requires std::is_copy_constructible_v<Node> {\n        int v = size();\n\
    \        assert(0 <= u && u < v && v < std::numeric_limits<int>::max());\n   \
    \     nodes.push_back(nodes[u]);\n        return v;\n    }\n    void set_next(int\
    \ u, const symbol_type &c, int v) {\n        assert(0 <= u && u < size() && -1\
    \ <= v && v < size());\n        nodes[u].out.set(c, v);\n    }\n    // Copy c\
    \ before growing nodes in case it comes from a state's payload.\n    int ensure(int\
    \ u, symbol_type c) {\n        int v = next(u, c);\n        if (v == -1) {\n \
    \           v = new_state();\n            set_next(u, c, v);\n        }\n    \
    \    return v;\n    }\n};\n"
  dependsOn: []
  isVerificationFile: false
  path: String/Automaton.hpp
  requiredBy:
  - String/Trie.hpp
  - String/XorTrie.hpp
  timestamp: '2027-01-02 02:13:07+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/0_custom/Automaton.test.cpp
  - test/0_custom/XorTrie.test.cpp
  - test/0_custom/Trie.test.cpp
  - test/1_library_checker/data_structure/set_xor_min.test.cpp
documentation_of: String/Automaton.hpp
layout: document
title: Automaton
---

`Automaton` is a base class for tries and other deterministic string automata. Each state has at most one explicit outgoing edge for each symbol. The derived class defines the entry states, the meaning of each state's data and any fallback rules.

```cpp
template<typename Transition = trans::Lowercase, typename State = void>
class Automaton;
```

State IDs are consecutive `int` values starting at zero. The missing edge marker is `-1`, so an edge back to state `0` is valid. With `State = void` there is no payload or subscript operator.

## Example

```cpp
struct DnaTrie : Automaton<trans::Chars<"ATCG">, int> {
    int insert(std::string_view s) {
        int u = 0;
        for (char c : s) u = ensure(u, c);
        ++(*this)[u];
        return u;
    }
};

DnaTrie trie;
int at = trie.insert("AT");
trie.insert("AT");
trie.insert("TC");
assert(trie[at] == 2);
assert(trie.next(at, 'C') == -1);

for (auto [c, v] : trie.edges(0)) {
    assert(trie.next(0, c) == v);  // c is 'A' or 'T'
}
```

In Aho–Corasick, a separate `go(u, c)` can follow failure links. In the example above, `go` from `AT` on `C` would reach `TC`. The explicit edges of `AT` remain empty.

## Transition types

| Type | Symbol type | Alphabet and iteration order |
|---|---|---|
| `trans::Lowercase` | `char` | `a` through `z` |
| `trans::Uppercase` | `char` | `A` through `Z` |
| `trans::Digits` | `char` | `0` through `9` |
| `trans::Byte` | `unsigned char` | All 256 byte values |
| `trans::Chars<"ATCG">` | `char` | Distinct characters in the given order |
| `trans::Ints<N>` | `int` | Integers from `0` through `N - 1` |
| `trans::Hash<T, Hasher>` | `T` | Any hashable key, unspecified order |

The dense types use an array of $\sigma$ state IDs per state, where $\sigma>0$ is the alphabet size. `Chars` builds one shared byte-to-index table at compile time. Duplicate characters are rejected. `Hash` uses an `std::unordered_map` per state and defaults to `std::hash<T>`. For example, `trans::Hash<long long>` supports large and negative symbols without coordinate compression.

A custom transition type supplies `symbol_type` and three operations on one state's outgoing edges. The default constructor creates an empty row. `get(c) const` returns the destination or `-1`. `set(c, v)` assigns a destination or removes the edge when `v == -1`. `edges() const` returns a range of existing `(symbol, destination)` pairs.

## Public interface

| Method | Effect |
|---|---|
| `size()` | Number of states, including entries |
| `reserve(n)` | Reserve storage for at least `n` states without creating any |
| `a[u]` | Mutable or const reference to the payload of state `u` when `State` is provided |
| `next(u, c)` | Look up an explicit edge without inserting anything. Missing edges and symbols outside a dense alphabet return `-1` |
| `edges(u)` | Read-only range of outgoing edges using the original symbols |

IDs remain valid as states are added. Growing the state vector can invalidate references and edge views. Finish iterating a row before mutating it or growing the vector.

## Protected interface

| Method | Effect |
|---|---|
| `Automaton(n = 1)` | Create `n` initial states with empty transitions and value-initialized data |
| `reset(n = 1)` | Discard all states and recreate `n` initial states |
| `new_state()` | Append an empty state and return its ID |
| `clone_state(u)` | Append a copy of state `u` and return the new ID |
| `set_next(u, c, v)` | Create or redirect the edge. Use `v = -1` to remove it |
| `ensure(u, c)` | Return the existing destination, or append a state and connect it |

Pass valid state IDs and use symbols in the configured alphabet when writing edges. The state count must fit in `int`. A derived class that calls `reset` must also reinitialize its own fields.

`clone_state(u)` requires copyable transition storage and payload. It copies the payload using its copy constructor and gives the clone its own outgoing edges. Destination IDs stay unchanged, so a self-loop on `u` becomes an edge from the clone to `u`. Incoming edges and descendants are untouched.

### Multiple entries

A palindromic tree can reserve two roots, even when the input symbols are large integers. The lengths and suffix links belong to the derived class.

```cpp
struct PalState {
    int len = 0, link = 0;
};

struct PalRoots : Automaton<trans::Hash<long long>, PalState> {
    static constexpr int odd_root = 0, even_root = 1;
    int last = even_root;

    PalRoots() : Automaton(2) {
        (*this)[odd_root] = {-1, odd_root};
        (*this)[even_root] = {0, odd_root};
    }
};
```

## Complexity

The following bounds assume constant-time payload operations, key comparisons and hashing. Appending states uses amortized vector growth. For hash transitions, $b_u$ is the number of buckets at state $u$. Iterating the built-in edge ranges allocates no additional storage.

| Operation | Dense | Hash |
|---|---|---|
| Initialize one state | $O(\sigma)$ | $O(1)$ |
| `clone_state(u)` | $O(\sigma)$ | $O(\deg(u)+b_u)$ |
| `next` or `set_next` | $O(1)$ | Expected amortized $O(1)$ |
| `ensure` on a missing edge | $O(\sigma)$ | Expected amortized $O(1)$ |
| Iterate `edges(u)` | $O(\sigma)$ | $O(\deg(u))$ |
