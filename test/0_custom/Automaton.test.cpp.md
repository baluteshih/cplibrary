---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: String/Automaton.hpp
    title: Automaton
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
  bundledCode: "#line 1 \"test/0_custom/Automaton.test.cpp\"\n#define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\
    \n#line 2 \"assumption.hpp\"\n\n#include <cassert>\n#include <bits/stdc++.h>\n\
    #line 3 \"test/0_custom/Automaton.test.cpp\"\n\n#line 2 \"String/Automaton.hpp\"\
    \n\nnamespace trans {\nnamespace detail {\n\ntemplate<typename T, int First, int\
    \ N>\nstruct Range {\n    using symbol_type = T;\n    static constexpr int size\
    \ = N;\n    static int index(T c) { return First <= c && c < First + N ? c - First\
    \ : -1; }\n    static T symbol(int i) { return static_cast<T>(First + i); }\n\
    };\n\ntemplate<std::size_t N>\nstruct FixedString {\n    char data[N];\n    constexpr\
    \ FixedString(const char (&s)[N]) { std::copy_n(s, N, data); }\n};\n\ntemplate<FixedString\
    \ S>\nstruct Alphabet {\n    using symbol_type = char;\n    static constexpr int\
    \ size = sizeof(S.data) - 1;\n    static constexpr auto table = [] {\n       \
    \ std::array<int, 256> pos;\n        pos.fill(-1);\n        for (int i = 0; i\
    \ < size; ++i) pos[static_cast<unsigned char>(S.data[i])] = i;\n        return\
    \ pos;\n    }();\n    static_assert(std::ranges::count(table, -1) == 256 - size,\
    \ \"Duplicate symbol in trans::Chars\");\n    static int index(char c) { return\
    \ table[static_cast<unsigned char>(c)]; }\n    static char symbol(int i) { return\
    \ S.data[i]; }\n};\n\ntemplate<typename A>\nclass Dense {\n    static_assert(A::size\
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
    \    return v;\n    }\n};\n#line 5 \"test/0_custom/Automaton.test.cpp\"\n\ntemplate<typename\
    \ Transition = trans::Lowercase, typename State = void>\nstruct Machine : Automaton<Transition,\
    \ State> {\n    using Base = Automaton<Transition, State>;\n    explicit Machine(int\
    \ n = 1) : Base(n) {}\n    using Base::new_state;\n    using Base::clone_state;\n\
    \    using Base::set_next;\n    using Base::ensure;\n    using Base::reset;\n\
    };\n\ntemplate<typename T>\nconcept HasState = requires(T &a) { a[0]; };\n\nstatic_assert(!HasState<Machine<>>);\n\
    static_assert(HasState<Machine<trans::Digits, int>>);\nstatic_assert(sizeof(trans::Chars<\"\
    ATCG\">) == 4 * sizeof(int));\n\ntemplate<typename Transition>\nvoid check(const\
    \ std::vector<typename Transition::symbol_type> &symbols) {\n    using T = typename\
    \ Transition::symbol_type;\n    Machine<Transition, int> a(2);\n    const auto\
    \ &view = a;\n    std::vector<std::map<T, int>> expected(2);\n    a[0] = -1;\n\
    \    std::mt19937 rng(880301);\n    for (int i = 0; i < 2000; ++i) {\n       \
    \ int u = rng() % expected.size();\n        T c = symbols[rng() % symbols.size()];\n\
    \        int v = expected[u].contains(c) ? expected[u].at(c) : -1;\n        assert(view.next(u,\
    \ c) == v);\n        if (i % 4 < 2) {\n            if (v == -1) {\n          \
    \      v = expected[u][c] = int(expected.size());\n                expected.emplace_back();\n\
    \            }\n            int id = a.ensure(u, c);\n            assert(id ==\
    \ v && a.ensure(u, c) == id);\n        }\n        else if (i % 4 == 2) {\n   \
    \         int dst = rng() % expected.size();\n            a.set_next(u, c, dst);\n\
    \            expected[u][c] = dst;\n        }\n        else {\n            a.set_next(u,\
    \ c, -1);\n            expected[u].erase(c);\n        }\n        assert(a.size()\
    \ == int(expected.size()));\n    }\n    a.reserve(2 * a.size());\n    assert(view[0]\
    \ == -1 && view[1] == 0);\n    for (int u = 0; u < a.size(); ++u) {\n        std::map<T,\
    \ int> actual;\n        for (auto [c, v] : view.edges(u)) {\n            assert(view.next(u,\
    \ c) == v && v >= 0 && !actual.contains(c));\n            actual[c] = v;\n   \
    \     }\n        assert(actual == expected[u]);\n    }\n    a.reset(2);\n    assert(a.size()\
    \ == 2 && a[0] == 0 && a[1] == 0);\n    assert(std::ranges::distance(a.edges(0))\
    \ == 0);\n    a.set_next(1, symbols[0], 0);\n    assert(a.ensure(1, symbols[0])\
    \ == 0 && a.size() == 2);\n    a.set_next(1, symbols[1], 1);\n    a[1] = 42;\n\
    \    int clone = a.clone_state(1);\n    assert(clone == 2 && a.size() == 3 &&\
    \ a[clone] == 42);\n    assert(a.next(clone, symbols[0]) == 0 && a.next(clone,\
    \ symbols[1]) == 1);\n    a[clone] = 13;\n    a.set_next(clone, symbols[0], clone);\n\
    \    a.set_next(1, symbols[1], -1);\n    assert(a[1] == 42 && a.next(1, symbols[0])\
    \ == 0 && a.next(clone, symbols[1]) == 1);\n    a.reset();\n    assert(a.size()\
    \ == 1 && a.next(0, symbols[0]) == -1);\n}\n\nvoid test() {\n    check<trans::Lowercase>({'a',\
    \ 'm', 'z'});\n    check<trans::Uppercase>({'A', 'M', 'Z'});\n    check<trans::Digits>({'0',\
    \ '5', '9'});\n    check<trans::Chars<\"ATCG\">>({'A', 'T', 'C', 'G'});\n    check<trans::Ints<5>>({0,\
    \ 2, 4});\n    check<trans::Hash<long long>>({LLONG_MIN, -1, 0, 1LL << 50, LLONG_MAX});\n\
    \    std::vector<unsigned char> bytes(256);\n    std::iota(bytes.begin(), bytes.end(),\
    \ 0);\n    check<trans::Byte>(bytes);\n\n    Machine<> lower;\n    assert(lower.next(0,\
    \ 'A') == -1);\n    int child = lower.ensure(0, 'a');\n    int copy = lower.clone_state(0);\n\
    \    assert(lower.next(copy, 'a') == child);\n    Machine<trans::Ints<5>> ids;\n\
    \    assert(ids.next(0, -1) == -1 && ids.next(0, 5) == -1);\n    Machine<trans::Chars<\"\
    ATCG\">> dna;\n    for (char c : std::string_view(\"GCTA\")) dna.ensure(0, c);\n\
    \    std::string order;\n    for (auto [c, v] : dna.edges(0)) order += c;\n  \
    \  assert(order == \"ATCG\" && dna.next(0, 'N') == -1);\n\n    trans::Chars<\"\
    \\0\\xff\"> binary;\n    binary.set('\\0', 0);\n    binary.set('\\xff', 1);\n\
    \    assert(binary.get('\\0') == 0 && binary.get('\\xff') == 1);\n\n    // An\
    \ AC fallback from AT to TC is not an explicit child of AT.\n    Machine<trans::Chars<\"\
    ATCG\">, int> ac;\n    int a = ac.ensure(0, 'A'), t = ac.ensure(0, 'T');\n   \
    \ int at = ac.ensure(a, 'T'), tc = ac.ensure(t, 'C');\n    ac[at] = t;\n    assert(ac.next(at,\
    \ 'C') == -1 && ac.next(ac[at], 'C') == tc);\n    assert(std::ranges::distance(ac.edges(at))\
    \ == 0);\n\n    // A key may refer to state data in the same vector that ensure\
    \ grows.\n    Machine<trans::Hash<std::string>, std::string> words(0);\n    int\
    \ root = words.new_state();\n    words[root] = \"first\";\n    int v = words.ensure(root,\
    \ words[root]);\n    assert(v == 1 && words.next(root, \"first\") == v);\n   \
    \ assert(words.next(root, \"missing\") == -1 && std::ranges::distance(words.edges(root))\
    \ == 1);\n    int clone = words.clone_state(root);\n    words[root].clear();\n\
    \    words.set_next(root, \"first\", -1);\n    assert(words[clone] == \"first\"\
    \ && words.next(clone, \"first\") == v);\n}\n\nint main() {\n    test();\n   \
    \ int a, b;\n    if (std::cin >> a >> b) std::cout << a + b << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\n#include \"assumption.hpp\"\
    \n\n#include \"String/Automaton.hpp\"\n\ntemplate<typename Transition = trans::Lowercase,\
    \ typename State = void>\nstruct Machine : Automaton<Transition, State> {\n  \
    \  using Base = Automaton<Transition, State>;\n    explicit Machine(int n = 1)\
    \ : Base(n) {}\n    using Base::new_state;\n    using Base::clone_state;\n   \
    \ using Base::set_next;\n    using Base::ensure;\n    using Base::reset;\n};\n\
    \ntemplate<typename T>\nconcept HasState = requires(T &a) { a[0]; };\n\nstatic_assert(!HasState<Machine<>>);\n\
    static_assert(HasState<Machine<trans::Digits, int>>);\nstatic_assert(sizeof(trans::Chars<\"\
    ATCG\">) == 4 * sizeof(int));\n\ntemplate<typename Transition>\nvoid check(const\
    \ std::vector<typename Transition::symbol_type> &symbols) {\n    using T = typename\
    \ Transition::symbol_type;\n    Machine<Transition, int> a(2);\n    const auto\
    \ &view = a;\n    std::vector<std::map<T, int>> expected(2);\n    a[0] = -1;\n\
    \    std::mt19937 rng(880301);\n    for (int i = 0; i < 2000; ++i) {\n       \
    \ int u = rng() % expected.size();\n        T c = symbols[rng() % symbols.size()];\n\
    \        int v = expected[u].contains(c) ? expected[u].at(c) : -1;\n        assert(view.next(u,\
    \ c) == v);\n        if (i % 4 < 2) {\n            if (v == -1) {\n          \
    \      v = expected[u][c] = int(expected.size());\n                expected.emplace_back();\n\
    \            }\n            int id = a.ensure(u, c);\n            assert(id ==\
    \ v && a.ensure(u, c) == id);\n        }\n        else if (i % 4 == 2) {\n   \
    \         int dst = rng() % expected.size();\n            a.set_next(u, c, dst);\n\
    \            expected[u][c] = dst;\n        }\n        else {\n            a.set_next(u,\
    \ c, -1);\n            expected[u].erase(c);\n        }\n        assert(a.size()\
    \ == int(expected.size()));\n    }\n    a.reserve(2 * a.size());\n    assert(view[0]\
    \ == -1 && view[1] == 0);\n    for (int u = 0; u < a.size(); ++u) {\n        std::map<T,\
    \ int> actual;\n        for (auto [c, v] : view.edges(u)) {\n            assert(view.next(u,\
    \ c) == v && v >= 0 && !actual.contains(c));\n            actual[c] = v;\n   \
    \     }\n        assert(actual == expected[u]);\n    }\n    a.reset(2);\n    assert(a.size()\
    \ == 2 && a[0] == 0 && a[1] == 0);\n    assert(std::ranges::distance(a.edges(0))\
    \ == 0);\n    a.set_next(1, symbols[0], 0);\n    assert(a.ensure(1, symbols[0])\
    \ == 0 && a.size() == 2);\n    a.set_next(1, symbols[1], 1);\n    a[1] = 42;\n\
    \    int clone = a.clone_state(1);\n    assert(clone == 2 && a.size() == 3 &&\
    \ a[clone] == 42);\n    assert(a.next(clone, symbols[0]) == 0 && a.next(clone,\
    \ symbols[1]) == 1);\n    a[clone] = 13;\n    a.set_next(clone, symbols[0], clone);\n\
    \    a.set_next(1, symbols[1], -1);\n    assert(a[1] == 42 && a.next(1, symbols[0])\
    \ == 0 && a.next(clone, symbols[1]) == 1);\n    a.reset();\n    assert(a.size()\
    \ == 1 && a.next(0, symbols[0]) == -1);\n}\n\nvoid test() {\n    check<trans::Lowercase>({'a',\
    \ 'm', 'z'});\n    check<trans::Uppercase>({'A', 'M', 'Z'});\n    check<trans::Digits>({'0',\
    \ '5', '9'});\n    check<trans::Chars<\"ATCG\">>({'A', 'T', 'C', 'G'});\n    check<trans::Ints<5>>({0,\
    \ 2, 4});\n    check<trans::Hash<long long>>({LLONG_MIN, -1, 0, 1LL << 50, LLONG_MAX});\n\
    \    std::vector<unsigned char> bytes(256);\n    std::iota(bytes.begin(), bytes.end(),\
    \ 0);\n    check<trans::Byte>(bytes);\n\n    Machine<> lower;\n    assert(lower.next(0,\
    \ 'A') == -1);\n    int child = lower.ensure(0, 'a');\n    int copy = lower.clone_state(0);\n\
    \    assert(lower.next(copy, 'a') == child);\n    Machine<trans::Ints<5>> ids;\n\
    \    assert(ids.next(0, -1) == -1 && ids.next(0, 5) == -1);\n    Machine<trans::Chars<\"\
    ATCG\">> dna;\n    for (char c : std::string_view(\"GCTA\")) dna.ensure(0, c);\n\
    \    std::string order;\n    for (auto [c, v] : dna.edges(0)) order += c;\n  \
    \  assert(order == \"ATCG\" && dna.next(0, 'N') == -1);\n\n    trans::Chars<\"\
    \\0\\xff\"> binary;\n    binary.set('\\0', 0);\n    binary.set('\\xff', 1);\n\
    \    assert(binary.get('\\0') == 0 && binary.get('\\xff') == 1);\n\n    // An\
    \ AC fallback from AT to TC is not an explicit child of AT.\n    Machine<trans::Chars<\"\
    ATCG\">, int> ac;\n    int a = ac.ensure(0, 'A'), t = ac.ensure(0, 'T');\n   \
    \ int at = ac.ensure(a, 'T'), tc = ac.ensure(t, 'C');\n    ac[at] = t;\n    assert(ac.next(at,\
    \ 'C') == -1 && ac.next(ac[at], 'C') == tc);\n    assert(std::ranges::distance(ac.edges(at))\
    \ == 0);\n\n    // A key may refer to state data in the same vector that ensure\
    \ grows.\n    Machine<trans::Hash<std::string>, std::string> words(0);\n    int\
    \ root = words.new_state();\n    words[root] = \"first\";\n    int v = words.ensure(root,\
    \ words[root]);\n    assert(v == 1 && words.next(root, \"first\") == v);\n   \
    \ assert(words.next(root, \"missing\") == -1 && std::ranges::distance(words.edges(root))\
    \ == 1);\n    int clone = words.clone_state(root);\n    words[root].clear();\n\
    \    words.set_next(root, \"first\", -1);\n    assert(words[clone] == \"first\"\
    \ && words.next(clone, \"first\") == v);\n}\n\nint main() {\n    test();\n   \
    \ int a, b;\n    if (std::cin >> a >> b) std::cout << a + b << '\\n';\n}\n"
  dependsOn:
  - assumption.hpp
  - String/Automaton.hpp
  isVerificationFile: true
  path: test/0_custom/Automaton.test.cpp
  requiredBy: []
  timestamp: '2027-01-02 02:13:07+08:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/0_custom/Automaton.test.cpp
layout: document
redirect_from:
- /verify/test/0_custom/Automaton.test.cpp
- /verify/test/0_custom/Automaton.test.cpp.html
title: test/0_custom/Automaton.test.cpp
---
