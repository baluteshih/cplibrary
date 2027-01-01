---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: String/Automaton.hpp
    title: Automaton
  - icon: ':heavy_check_mark:'
    path: String/XorTrie.hpp
    title: XOR Trie
  - icon: ':question:'
    path: assumption.hpp
    title: assumption.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/aplusb
    links:
    - https://judge.yosupo.jp/problem/aplusb
  bundledCode: "#line 1 \"test/0_custom/XorTrie.test.cpp\"\n#define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\
    \n#line 2 \"assumption.hpp\"\n\n#include <cassert>\n#include <bits/stdc++.h>\n\
    #line 3 \"test/0_custom/XorTrie.test.cpp\"\n\n#line 2 \"String/XorTrie.hpp\"\n\
    \n#line 2 \"String/Automaton.hpp\"\n\nnamespace trans {\nnamespace detail {\n\n\
    template<typename T, int First, int N>\nstruct Range {\n    using symbol_type\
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
    \    return v;\n    }\n};\n#line 4 \"String/XorTrie.hpp\"\n\ntemplate<std::unsigned_integral\
    \ T = unsigned int, int Bits = std::numeric_limits<T>::digits>\nclass XorTrie\
    \ : private Automaton<trans::Ints<2>, int> {\n    static_assert(0 < Bits && Bits\
    \ <= std::numeric_limits<T>::digits);\n    static constexpr T max_key = std::numeric_limits<T>::max()\
    \ >> (std::numeric_limits<T>::digits - Bits);\n    static constexpr int root =\
    \ 0;\n    T mask = 0; // A path spelling p represents the value p ^ mask.\n\n\
    \    int count_state(int u) const { return u == -1 ? 0 : (*this)[u]; }\n    int\
    \ leaf(T x, std::array<int, Bits> *path = nullptr) const {\n        if (x > max_key)\
    \ return -1;\n        x ^= mask;\n        int u = root;\n        for (int i =\
    \ Bits - 1; i >= 0; --i) {\n            if (path) (*path)[i] = u;\n          \
    \  u = next(u, (x >> i) & 1);\n            if (u == -1) return -1;\n        }\n\
    \        return u;\n    }\n\npublic:\n    int size() const { return (*this)[root];\
    \ }\n    bool empty() const { return size() == 0; }\n    int count(T x) const\
    \ { return count_state(leaf(x)); }\n\n    void insert(T x) {\n        assert(x\
    \ <= max_key && size() < std::numeric_limits<int>::max());\n        x ^= mask;\n\
    \        int u = root;\n        ++(*this)[u];\n        for (int i = Bits - 1;\
    \ i >= 0; --i) {\n            u = ensure(u, (x >> i) & 1);\n            ++(*this)[u];\n\
    \        }\n    }\n    bool erase(T x) {\n        std::array<int, Bits> path;\n\
    \        int u = leaf(x, &path);\n        if (!count_state(u)) return false;\n\
    \        --(*this)[u];\n        for (int v : path) --(*this)[v];\n        return\
    \ true;\n    }\n    void xor_all(T x) {\n        assert(x <= max_key);\n     \
    \   mask ^= x;\n    }\n\n    // Zero-based rank among the XOR results, counting\
    \ duplicates.\n    T kth_xor(T x, int k) const {\n        assert(0 <= k && k <\
    \ size());\n        T result = x & ~max_key;\n        x ^= mask;\n        int\
    \ u = root;\n        for (int i = Bits - 1; i >= 0; --i) {\n            int b\
    \ = (x >> i) & 1;\n            int v = next(u, b), cnt = count_state(v);\n   \
    \         if (k < cnt) u = v;\n            else {\n                k -= cnt;\n\
    \                result |= T(1) << i;\n                u = next(u, b ^ 1);\n \
    \           }\n        }\n        return result;\n    }\n    T kth(int k) const\
    \ { return kth_xor(0, k); }\n    T min_xor(T x) const { return kth_xor(x, 0);\
    \ }\n    T max_xor(T x) const { return kth_xor(x, size() - 1); }\n\n    template<std::integral\
    \ U>\n    int count_xor_less(T x, U k) const {\n        if (k <= 0) return 0;\n\
    \        // All results share the high bits of x. Compare before narrowing k.\n\
    \        using Wide = std::common_type_t<T, U>;\n        if ((Wide(x) ^ Wide(k))\
    \ > max_key) return Wide(x) < Wide(k) ? size() : 0;\n        x ^= mask;\n    \
    \    int u = root, ans = 0;\n        for (int i = Bits - 1; i >= 0 && u != -1;\
    \ --i) {\n            int b = (x >> i) & 1;\n            if ((T(k) >> i) & 1)\
    \ {\n                ans += count_state(next(u, b));\n                b ^= 1;\n\
    \            }\n            u = next(u, b);\n        }\n        return ans;\n\
    \    }\n    int order_of_key(std::integral auto x) const { return count_xor_less(0,\
    \ x); }\n};\n#line 5 \"test/0_custom/XorTrie.test.cpp\"\n\ntemplate<typename T,\
    \ int Bits = std::numeric_limits<T>::digits>\nvoid check() {\n    constexpr T\
    \ mask = std::numeric_limits<T>::max() >> (std::numeric_limits<T>::digits - Bits);\n\
    \    std::mt19937_64 rng(880301);\n    XorTrie<T, Bits> trie;\n    std::vector<T>\
    \ values;\n    for (int step = 0; step < 5000; ++step) {\n        T x = rng()\
    \ & mask;\n        if (!values.empty() && rng() % 2) x = values[rng() % values.size()];\n\
    \        int op = rng() % 5;\n        if (op < 2 && values.size() < 50) {\n  \
    \          trie.insert(x);\n            values.push_back(x);\n        }\n    \
    \    else if (op == 4) {\n            trie.xor_all(x);\n            for (T &v\
    \ : values) v ^= x;\n        }\n        else {\n            auto it = std::ranges::find(values,\
    \ x);\n            bool erased = trie.erase(x);\n            assert(erased ==\
    \ (it != values.end()));\n            if (it != values.end()) values.erase(it);\n\
    \        }\n        std::ranges::sort(values);\n        assert(trie.empty() ==\
    \ values.empty() && trie.size() == int(values.size()));\n        assert(trie.count(x)\
    \ == std::ranges::count(values, x));\n        assert(trie.order_of_key(x) == std::ranges::lower_bound(values,\
    \ x) - values.begin());\n\n        T q = rng();\n        std::vector<T> results\
    \ = values;\n        for (T &v : results) v ^= q;\n        std::ranges::sort(results);\n\
    \        T bound = rng();\n        if (!results.empty()) {\n            int k\
    \ = rng() % results.size();\n            assert(trie.kth(k) == values[k] && trie.kth_xor(q,\
    \ k) == results[k]);\n            assert(trie.min_xor(q) == results.front() &&\
    \ trie.max_xor(q) == results.back());\n            if (rng() % 2) bound = results[k];\n\
    \        }\n        assert(trie.count_xor_less(q, bound) == std::ranges::lower_bound(results,\
    \ bound) - results.begin());\n    }\n}\n\nvoid boundaries() {\n    XorTrie<unsigned,\
    \ 4> small;\n    small.xor_all(9);\n    small.insert(1);\n    small.insert(1);\n\
    \    small.insert(15);\n    small.xor_all(3);\n    assert(small.count(2) == 2\
    \ && small.count(18) == 0);\n    assert(!small.erase(18) && small.size() == 3);\n\
    \    assert(small.order_of_key(-1) == 0 && small.order_of_key(16) == 3);\n   \
    \ assert(small.count_xor_less(32, 34) == 0 && small.count_xor_less(32, 35) ==\
    \ 2);\n    assert(small.min_xor(32) == 34 && small.max_xor(32) == 44);\n    assert(small.erase(2)\
    \ && small.erase(2) && !small.erase(2));\n    assert(small.min_xor(0) == 12 &&\
    \ small.erase(12) && small.empty());\n    small.xor_all(15);\n    small.insert(13);\n\
    \    assert(small.kth(0) == 13 && small.count(13) == 1);\n\n    XorTrie<> full;\n\
    \    full.insert(0);\n    full.insert(UINT_MAX);\n    assert(full.order_of_key(1ULL\
    \ + UINT_MAX) == 2);\n    assert(full.count_xor_less(UINT_MAX, 1) == 1);\n\n \
    \   XorTrie<unsigned long long> wide;\n    wide.insert(0);\n    wide.insert(1ULL\
    \ << 63);\n    wide.insert(ULLONG_MAX);\n    wide.xor_all(ULLONG_MAX);\n    assert(wide.kth(0)\
    \ == 0 && wide.kth(1) == LLONG_MAX && wide.kth(2) == ULLONG_MAX);\n    assert(wide.count_xor_less(0,\
    \ ULLONG_MAX) == 2);\n    assert(wide.count_xor_less(0, __uint128_t(1) << 64)\
    \ == 3);\n}\n\nint main() {\n    boundaries();\n    check<unsigned char, 1>();\n\
    \    check<unsigned char>();\n    check<unsigned, 5>();\n    check<unsigned, 30>();\n\
    \    check<unsigned>();\n    check<unsigned long long>();\n    int a, b;\n   \
    \ if (std::cin >> a >> b) std::cout << a + b << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\n#include \"assumption.hpp\"\
    \n\n#include \"String/XorTrie.hpp\"\n\ntemplate<typename T, int Bits = std::numeric_limits<T>::digits>\n\
    void check() {\n    constexpr T mask = std::numeric_limits<T>::max() >> (std::numeric_limits<T>::digits\
    \ - Bits);\n    std::mt19937_64 rng(880301);\n    XorTrie<T, Bits> trie;\n   \
    \ std::vector<T> values;\n    for (int step = 0; step < 5000; ++step) {\n    \
    \    T x = rng() & mask;\n        if (!values.empty() && rng() % 2) x = values[rng()\
    \ % values.size()];\n        int op = rng() % 5;\n        if (op < 2 && values.size()\
    \ < 50) {\n            trie.insert(x);\n            values.push_back(x);\n   \
    \     }\n        else if (op == 4) {\n            trie.xor_all(x);\n         \
    \   for (T &v : values) v ^= x;\n        }\n        else {\n            auto it\
    \ = std::ranges::find(values, x);\n            bool erased = trie.erase(x);\n\
    \            assert(erased == (it != values.end()));\n            if (it != values.end())\
    \ values.erase(it);\n        }\n        std::ranges::sort(values);\n        assert(trie.empty()\
    \ == values.empty() && trie.size() == int(values.size()));\n        assert(trie.count(x)\
    \ == std::ranges::count(values, x));\n        assert(trie.order_of_key(x) == std::ranges::lower_bound(values,\
    \ x) - values.begin());\n\n        T q = rng();\n        std::vector<T> results\
    \ = values;\n        for (T &v : results) v ^= q;\n        std::ranges::sort(results);\n\
    \        T bound = rng();\n        if (!results.empty()) {\n            int k\
    \ = rng() % results.size();\n            assert(trie.kth(k) == values[k] && trie.kth_xor(q,\
    \ k) == results[k]);\n            assert(trie.min_xor(q) == results.front() &&\
    \ trie.max_xor(q) == results.back());\n            if (rng() % 2) bound = results[k];\n\
    \        }\n        assert(trie.count_xor_less(q, bound) == std::ranges::lower_bound(results,\
    \ bound) - results.begin());\n    }\n}\n\nvoid boundaries() {\n    XorTrie<unsigned,\
    \ 4> small;\n    small.xor_all(9);\n    small.insert(1);\n    small.insert(1);\n\
    \    small.insert(15);\n    small.xor_all(3);\n    assert(small.count(2) == 2\
    \ && small.count(18) == 0);\n    assert(!small.erase(18) && small.size() == 3);\n\
    \    assert(small.order_of_key(-1) == 0 && small.order_of_key(16) == 3);\n   \
    \ assert(small.count_xor_less(32, 34) == 0 && small.count_xor_less(32, 35) ==\
    \ 2);\n    assert(small.min_xor(32) == 34 && small.max_xor(32) == 44);\n    assert(small.erase(2)\
    \ && small.erase(2) && !small.erase(2));\n    assert(small.min_xor(0) == 12 &&\
    \ small.erase(12) && small.empty());\n    small.xor_all(15);\n    small.insert(13);\n\
    \    assert(small.kth(0) == 13 && small.count(13) == 1);\n\n    XorTrie<> full;\n\
    \    full.insert(0);\n    full.insert(UINT_MAX);\n    assert(full.order_of_key(1ULL\
    \ + UINT_MAX) == 2);\n    assert(full.count_xor_less(UINT_MAX, 1) == 1);\n\n \
    \   XorTrie<unsigned long long> wide;\n    wide.insert(0);\n    wide.insert(1ULL\
    \ << 63);\n    wide.insert(ULLONG_MAX);\n    wide.xor_all(ULLONG_MAX);\n    assert(wide.kth(0)\
    \ == 0 && wide.kth(1) == LLONG_MAX && wide.kth(2) == ULLONG_MAX);\n    assert(wide.count_xor_less(0,\
    \ ULLONG_MAX) == 2);\n    assert(wide.count_xor_less(0, __uint128_t(1) << 64)\
    \ == 3);\n}\n\nint main() {\n    boundaries();\n    check<unsigned char, 1>();\n\
    \    check<unsigned char>();\n    check<unsigned, 5>();\n    check<unsigned, 30>();\n\
    \    check<unsigned>();\n    check<unsigned long long>();\n    int a, b;\n   \
    \ if (std::cin >> a >> b) std::cout << a + b << '\\n';\n}\n"
  dependsOn:
  - assumption.hpp
  - String/XorTrie.hpp
  - String/Automaton.hpp
  isVerificationFile: true
  path: test/0_custom/XorTrie.test.cpp
  requiredBy: []
  timestamp: '2027-01-02 02:13:07+08:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/0_custom/XorTrie.test.cpp
layout: document
redirect_from:
- /verify/test/0_custom/XorTrie.test.cpp
- /verify/test/0_custom/XorTrie.test.cpp.html
title: test/0_custom/XorTrie.test.cpp
---
