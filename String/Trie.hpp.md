---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Algebra/NullFunc.hpp
    title: Algebra/NullFunc.hpp
  - icon: ':heavy_check_mark:'
    path: String/Automaton.hpp
    title: Automaton
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/0_custom/Trie.test.cpp
    title: test/0_custom/Trie.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"String/Trie.hpp\"\n\n#line 2 \"Algebra/NullFunc.hpp\"\n\n\
    struct NullFunc {\n    constexpr void operator()(auto&&...) const {}\n};\n#line\
    \ 2 \"String/Automaton.hpp\"\n\nnamespace trans {\nnamespace detail {\n\ntemplate<typename\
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
    \    return v;\n    }\n};\n#line 5 \"String/Trie.hpp\"\n\ntemplate<typename Transition\
    \ = trans::Lowercase, typename State = void>\nclass Trie : public Automaton<Transition,\
    \ State> {\n    using super = Automaton<Transition, State>;\n\n    template<typename\
    \ Range>\n    static decltype(auto) symbols(Range &s) {\n        if constexpr\
    \ (std::is_bounded_array_v<Range> && std::is_convertible_v<Range&, std::string_view>)\
    \ {\n            std::string_view v(s, std::size(s));\n            // Preserve\
    \ embedded nulls in literals. A writable C buffer may have spare capacity.\n \
    \           if constexpr (std::is_const_v<Range>) v.remove_suffix(v.back() ==\
    \ '\\0');\n            else v = v.substr(0, v.find('\\0'));\n            return\
    \ v;\n        }\n        else if constexpr (std::is_pointer_v<Range>) return std::string_view(s);\n\
    \        else return (s);\n    }\n\npublic:\n    static constexpr int root = 0;\n\
    \    using super::ensure;\n    Trie() = default;\n    void clear() { this->reset();\
    \ }\n\n    // Call f on the starting state and each successive prefix, including\
    \ existing ones.\n    template<typename F>\n    requires (std::invocable<F&, int,\
    \ int> || std::invocable<F&, int, int, bool>)\n    int insert(auto &&s, F &&f,\
    \ int u = root) {\n        assert(0 <= u && u < this->size());\n        int depth\
    \ = 0;\n        auto visit = [&](bool created) {\n            if constexpr (std::invocable<F&,\
    \ int, int, bool>) std::invoke(f, u, depth, created);\n            else std::invoke(f,\
    \ u, depth);\n        };\n        visit(false);\n        for (auto &&c : symbols(s))\
    \ {\n            int n = this->size();\n            u = ensure(u, c);\n      \
    \      ++depth;\n            visit(u == n);\n        }\n        return u;\n  \
    \  }\n    int insert(auto &&s, int u = root) {\n        return insert(s, NullFunc{},\
    \ u);\n    }\n\n    // A missing edge stops the walk after the longest matching\
    \ prefix.\n    template<typename F>\n    int walk(auto &&s, F &&f, int u = root)\
    \ const {\n        assert(0 <= u && u < this->size());\n        int depth = 0;\n\
    \        std::invoke(f, u, depth);\n        for (auto &&c : symbols(s)) {\n  \
    \          u = this->next(u, c);\n            if (u == -1) return -1;\n      \
    \      std::invoke(f, u, ++depth);\n        }\n        return u;\n    }\n    int\
    \ find_path(auto &&s, int u = root) const {\n        return walk(s, NullFunc{},\
    \ u);\n    }\n};\n"
  code: "#pragma once\n\n#include \"Algebra/NullFunc.hpp\"\n#include \"String/Automaton.hpp\"\
    \n\ntemplate<typename Transition = trans::Lowercase, typename State = void>\n\
    class Trie : public Automaton<Transition, State> {\n    using super = Automaton<Transition,\
    \ State>;\n\n    template<typename Range>\n    static decltype(auto) symbols(Range\
    \ &s) {\n        if constexpr (std::is_bounded_array_v<Range> && std::is_convertible_v<Range&,\
    \ std::string_view>) {\n            std::string_view v(s, std::size(s));\n   \
    \         // Preserve embedded nulls in literals. A writable C buffer may have\
    \ spare capacity.\n            if constexpr (std::is_const_v<Range>) v.remove_suffix(v.back()\
    \ == '\\0');\n            else v = v.substr(0, v.find('\\0'));\n            return\
    \ v;\n        }\n        else if constexpr (std::is_pointer_v<Range>) return std::string_view(s);\n\
    \        else return (s);\n    }\n\npublic:\n    static constexpr int root = 0;\n\
    \    using super::ensure;\n    Trie() = default;\n    void clear() { this->reset();\
    \ }\n\n    // Call f on the starting state and each successive prefix, including\
    \ existing ones.\n    template<typename F>\n    requires (std::invocable<F&, int,\
    \ int> || std::invocable<F&, int, int, bool>)\n    int insert(auto &&s, F &&f,\
    \ int u = root) {\n        assert(0 <= u && u < this->size());\n        int depth\
    \ = 0;\n        auto visit = [&](bool created) {\n            if constexpr (std::invocable<F&,\
    \ int, int, bool>) std::invoke(f, u, depth, created);\n            else std::invoke(f,\
    \ u, depth);\n        };\n        visit(false);\n        for (auto &&c : symbols(s))\
    \ {\n            int n = this->size();\n            u = ensure(u, c);\n      \
    \      ++depth;\n            visit(u == n);\n        }\n        return u;\n  \
    \  }\n    int insert(auto &&s, int u = root) {\n        return insert(s, NullFunc{},\
    \ u);\n    }\n\n    // A missing edge stops the walk after the longest matching\
    \ prefix.\n    template<typename F>\n    int walk(auto &&s, F &&f, int u = root)\
    \ const {\n        assert(0 <= u && u < this->size());\n        int depth = 0;\n\
    \        std::invoke(f, u, depth);\n        for (auto &&c : symbols(s)) {\n  \
    \          u = this->next(u, c);\n            if (u == -1) return -1;\n      \
    \      std::invoke(f, u, ++depth);\n        }\n        return u;\n    }\n    int\
    \ find_path(auto &&s, int u = root) const {\n        return walk(s, NullFunc{},\
    \ u);\n    }\n};\n"
  dependsOn:
  - Algebra/NullFunc.hpp
  - String/Automaton.hpp
  isVerificationFile: false
  path: String/Trie.hpp
  requiredBy: []
  timestamp: '2027-01-02 02:25:40+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/0_custom/Trie.test.cpp
documentation_of: String/Trie.hpp
layout: document
title: Trie
---

A trie stores one state per distinct prefix. State IDs start at zero and `Trie<>::root` is always `0`. Calling `insert` twice on the same word returns the same endpoint. Every prefix is searchable, even if it has never been inserted as a complete word.

```cpp
template<typename Transition = trans::Lowercase, typename State = void>
class Trie;
```

## Extending an existing prefix

```cpp
Trie<> trie;
int apple = trie.insert("apple");
int app = trie.find_path("app");
int apply = trie.insert("ly", app);
assert(trie.find_path("le", app) == apple);
assert(trie.find_path("apply") == apply);
assert(trie.find_path("ape") == -1);
assert(trie.size() == 7);
```

## Path operations

| Method | Effect |
|---|---|
| `insert(s, u = root)` | Follow `s` from `u`, creating missing states. Return the endpoint ID |
| `insert(s, f, u = root)` | Insert the same path and call `f` on each visited state |
| `find_path(s, u = root)` | Return the endpoint ID, or `-1` on the first missing edge |
| `walk(s, f, u = root)` | Look up the path and call `f` on each matched state. Return the endpoint ID or `-1` |
| `ensure(u, c)` | Return the child for one symbol, creating it if absent |
| `clear()` | Discard all states and recreate the root with default data |

All path operations return `u` for an empty input. `find_path` and `walk` are const. `Trie` publicly inherits from `Automaton<Transition, State>`, which provides `size()`, `reserve(n)`, `next(u, c)`, `edges(u)` and, when `State` is provided, `trie[u]`. Size counts states including the root.

## Callbacks and state data

Both `insert` and `walk` accept `f(int id, int depth)`. The starting state is visited at depth zero. Each consumed symbol increases the depth by one, relative to the given start. If a lookup fails, callbacks for the longest matching prefix have already run.

`insert` also accepts `f(int id, int depth, bool created)`. The three-argument form takes priority if both forms are callable. `created` is true exactly when that step creates a state. It is always false for the start.

```cpp
Trie<trans::Chars<"ATCG">, int> dna;
auto visit = [&](int u, int depth, bool created) {
    if (created) dna[u] = depth;
};
int at = dna.insert("AT", visit);
dna.insert("AC", visit);
assert(dna[at] == 2);

int matched = 0;
int result = dna.walk("ATG", [&](int, int depth) {
    matched = depth;
});
assert(result == -1 && matched == 2);
```

Callbacks may update state data. Use IDs across insertions because vector growth can invalidate references and edge views. Avoid changing the topology during a traversal.

## Inputs

Use any of the transition types from `Automaton`. Insertions require symbols in the configured alphabet. Strings, string views and input ranges can be passed directly.

```cpp
Trie<trans::Hash<long long>> ids;
int v = ids.insert(std::vector<long long>{1LL << 45, -3, 0});
assert(ids.find_path(std::array{1LL << 45, -3LL, 0LL}) == v);
```

A string literal or other `const char[N]` input drops one trailing null if present and preserves embedded nulls. Writable `char[N]` buffers stop at the first null or the array bound. Character pointers must be null-terminated. For binary data, use a range or a `std::string_view` with an explicit length to keep every byte.

## Complexity

Let $m$ be the input length, $k$ the number of new states and $\sigma$ the dense alphabet size. Assuming constant-time callbacks, payload operations and symbol operations, lookups take $O(m+1)$ time. Insertion takes amortized $O(m+1+k\sigma)$ time with dense transitions. With `trans::Hash`, both bounds are expected $O(m+1)$. Traversal uses $O(1)$ extra space and calls the visitor as it advances.
