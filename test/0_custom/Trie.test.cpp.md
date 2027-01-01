---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Algebra/NullFunc.hpp
    title: Algebra/NullFunc.hpp
  - icon: ':heavy_check_mark:'
    path: String/Automaton.hpp
    title: Automaton
  - icon: ':heavy_check_mark:'
    path: String/Trie.hpp
    title: Trie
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
  bundledCode: "#line 1 \"test/0_custom/Trie.test.cpp\"\n#define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\
    \n#line 2 \"assumption.hpp\"\n\n#include <cassert>\n#include <bits/stdc++.h>\n\
    #line 3 \"test/0_custom/Trie.test.cpp\"\n\n#line 2 \"String/Trie.hpp\"\n\n#line\
    \ 2 \"Algebra/NullFunc.hpp\"\n\nstruct NullFunc {\n    constexpr void operator()(auto&&...)\
    \ const {}\n};\n#line 2 \"String/Automaton.hpp\"\n\nnamespace trans {\nnamespace\
    \ detail {\n\ntemplate<typename T, int First, int N>\nstruct Range {\n    using\
    \ symbol_type = T;\n    static constexpr int size = N;\n    static int index(T\
    \ c) { return First <= c && c < First + N ? c - First : -1; }\n    static T symbol(int\
    \ i) { return static_cast<T>(First + i); }\n};\n\ntemplate<std::size_t N>\nstruct\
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
    \ u);\n    }\n};\n#line 5 \"test/0_custom/Trie.test.cpp\"\n\ntemplate<typename\
    \ Transition>\nvoid check(const std::vector<typename Transition::symbol_type>\
    \ &alphabet) {\n    using Word = std::vector<typename Transition::symbol_type>;\n\
    \    Trie<Transition, int> trie;\n    std::map<Word, int> id;\n    std::vector<Word>\
    \ paths(1);\n    id[{}] = 0;\n    std::mt19937 rng(880301);\n\n    for (int i\
    \ = 0; i < 500; ++i) {\n        int start = rng() % 2 ? 0 : rng() % paths.size();\n\
    \        Word s(rng() % 8);\n        for (auto &c : s) c = alphabet[rng() % alphabet.size()];\n\
    \n        Word prefix = paths[start];\n        std::vector<int> path{start};\n\
    \        int before = trie.size();\n        for (auto c : s) {\n            prefix.push_back(c);\n\
    \            auto [it, created] = id.emplace(prefix, int(paths.size()));\n   \
    \         if (created) paths.push_back(prefix);\n            path.push_back(it->second);\n\
    \        }\n\n        const auto &view = trie;\n        int visited = 0;\n   \
    \     auto visit = [&](int u, int depth) {\n            assert(depth == visited\
    \ && u == path[depth] && u < before);\n            ++visited;\n        };\n  \
    \      int found = view.walk(s, visit, start);\n        int expected = path.back()\
    \ < before ? path.back() : -1;\n        assert(found == expected && view.find_path(s,\
    \ start) == expected);\n        assert(visited == std::ranges::count_if(path,\
    \ [&](int u) { return u < before; }));\n        assert(trie.size() == before);\n\
    \n        visited = 0;\n        int end = trie.insert(s, [&](int u, int depth,\
    \ bool created) {\n            assert(depth == visited && u == path[depth] &&\
    \ created == (u >= before));\n            if (created) assert(trie[u] == 0);\n\
    \            trie[u] = u;\n            ++visited;\n        }, start);\n      \
    \  assert(visited == int(path.size()) && end == path.back());\n        assert(view.find_path(prefix)\
    \ == end && view[end] == end);\n        assert(trie.insert(s, start) == end &&\
    \ trie.size() == int(paths.size()));\n    }\n}\n\nvoid test() {\n    Trie<> trie;\n\
    \    trie.reserve(16);\n    int apple = trie.insert(\"apple\");\n    int app =\
    \ trie.find_path(std::string_view(\"app\"));\n    int apply = trie.insert(\"ly\"\
    , app);\n    assert(app != -1 && apple != apply && trie.size() == 7);\n    assert(trie.find_path(std::string(\"\
    apply\")) == apply);\n    assert(trie.ensure(app, 'l') == trie.find_path(\"appl\"\
    ));\n    assert(trie.find_path(\"ape\") == -1 && trie.find_path(\"A\") == -1);\n\
    \n    std::vector<int> seen;\n    int result = trie.walk(\"lz\", [&](int u, int\
    \ depth) {\n        assert(depth == int(seen.size()));\n        seen.push_back(u);\n\
    \    }, app);\n    assert(result == -1 && seen == std::vector<int>({app, trie.next(app,\
    \ 'l')}));\n    assert(trie.insert(\"\") == trie.root && trie.find_path(\"\",\
    \ app) == app);\n\n    Trie<trans::Lowercase, int> info;\n    auto visit = [&](int\
    \ u, int) { ++info[u]; };\n    info.insert(\"abc\", visit);\n    info.insert(\"\
    abd\", visit);\n    assert(info[0] == 2 && info[info.find_path(\"ab\")] == 2);\n\
    \    assert(info[info.find_path(\"abc\")] == 1);\n    info.clear();\n    assert(info.size()\
    \ == 1 && info[0] == 0 && info.find_path(\"a\") == -1);\n\n    Trie<trans::Byte>\
    \ bytes;\n    int end = bytes.insert(\"a\\0b\");\n    assert(bytes.size() == 4\
    \ && bytes.find_path(std::string_view(\"a\\0b\", 3)) == end);\n    assert(bytes.find_path(std::array{'a',\
    \ '\\0', 'b'}) == end);\n    char buf[8] = \"ab\";\n    const char *ptr = buf;\n\
    \    int ab = bytes.insert(buf);\n    assert(bytes.find_path(ptr) == ab && ab\
    \ != end);\n    char raw[] = {'a', 'b'};\n    assert(bytes.find_path(raw) == ab);\n\
    \n    Trie<trans::Hash<long long>> sparse;\n    std::istringstream stream(\"1\
    \ -2 0\");\n    int v = sparse.insert(std::views::istream<int>(stream));\n   \
    \ assert(sparse.find_path(std::array{1LL, -2LL, 0LL}) == v);\n\n    check<trans::Chars<\"\
    ATCG\">>({'A', 'T', 'C', 'G'});\n    check<trans::Ints<3>>({0, 1, 2});\n    check<trans::Hash<long\
    \ long>>({LLONG_MIN, 0, -1, 1LL << 45, LLONG_MAX});\n}\n\nint main() {\n    test();\n\
    \    int a, b;\n    if (std::cin >> a >> b) std::cout << a + b << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\n#include \"assumption.hpp\"\
    \n\n#include \"String/Trie.hpp\"\n\ntemplate<typename Transition>\nvoid check(const\
    \ std::vector<typename Transition::symbol_type> &alphabet) {\n    using Word =\
    \ std::vector<typename Transition::symbol_type>;\n    Trie<Transition, int> trie;\n\
    \    std::map<Word, int> id;\n    std::vector<Word> paths(1);\n    id[{}] = 0;\n\
    \    std::mt19937 rng(880301);\n\n    for (int i = 0; i < 500; ++i) {\n      \
    \  int start = rng() % 2 ? 0 : rng() % paths.size();\n        Word s(rng() % 8);\n\
    \        for (auto &c : s) c = alphabet[rng() % alphabet.size()];\n\n        Word\
    \ prefix = paths[start];\n        std::vector<int> path{start};\n        int before\
    \ = trie.size();\n        for (auto c : s) {\n            prefix.push_back(c);\n\
    \            auto [it, created] = id.emplace(prefix, int(paths.size()));\n   \
    \         if (created) paths.push_back(prefix);\n            path.push_back(it->second);\n\
    \        }\n\n        const auto &view = trie;\n        int visited = 0;\n   \
    \     auto visit = [&](int u, int depth) {\n            assert(depth == visited\
    \ && u == path[depth] && u < before);\n            ++visited;\n        };\n  \
    \      int found = view.walk(s, visit, start);\n        int expected = path.back()\
    \ < before ? path.back() : -1;\n        assert(found == expected && view.find_path(s,\
    \ start) == expected);\n        assert(visited == std::ranges::count_if(path,\
    \ [&](int u) { return u < before; }));\n        assert(trie.size() == before);\n\
    \n        visited = 0;\n        int end = trie.insert(s, [&](int u, int depth,\
    \ bool created) {\n            assert(depth == visited && u == path[depth] &&\
    \ created == (u >= before));\n            if (created) assert(trie[u] == 0);\n\
    \            trie[u] = u;\n            ++visited;\n        }, start);\n      \
    \  assert(visited == int(path.size()) && end == path.back());\n        assert(view.find_path(prefix)\
    \ == end && view[end] == end);\n        assert(trie.insert(s, start) == end &&\
    \ trie.size() == int(paths.size()));\n    }\n}\n\nvoid test() {\n    Trie<> trie;\n\
    \    trie.reserve(16);\n    int apple = trie.insert(\"apple\");\n    int app =\
    \ trie.find_path(std::string_view(\"app\"));\n    int apply = trie.insert(\"ly\"\
    , app);\n    assert(app != -1 && apple != apply && trie.size() == 7);\n    assert(trie.find_path(std::string(\"\
    apply\")) == apply);\n    assert(trie.ensure(app, 'l') == trie.find_path(\"appl\"\
    ));\n    assert(trie.find_path(\"ape\") == -1 && trie.find_path(\"A\") == -1);\n\
    \n    std::vector<int> seen;\n    int result = trie.walk(\"lz\", [&](int u, int\
    \ depth) {\n        assert(depth == int(seen.size()));\n        seen.push_back(u);\n\
    \    }, app);\n    assert(result == -1 && seen == std::vector<int>({app, trie.next(app,\
    \ 'l')}));\n    assert(trie.insert(\"\") == trie.root && trie.find_path(\"\",\
    \ app) == app);\n\n    Trie<trans::Lowercase, int> info;\n    auto visit = [&](int\
    \ u, int) { ++info[u]; };\n    info.insert(\"abc\", visit);\n    info.insert(\"\
    abd\", visit);\n    assert(info[0] == 2 && info[info.find_path(\"ab\")] == 2);\n\
    \    assert(info[info.find_path(\"abc\")] == 1);\n    info.clear();\n    assert(info.size()\
    \ == 1 && info[0] == 0 && info.find_path(\"a\") == -1);\n\n    Trie<trans::Byte>\
    \ bytes;\n    int end = bytes.insert(\"a\\0b\");\n    assert(bytes.size() == 4\
    \ && bytes.find_path(std::string_view(\"a\\0b\", 3)) == end);\n    assert(bytes.find_path(std::array{'a',\
    \ '\\0', 'b'}) == end);\n    char buf[8] = \"ab\";\n    const char *ptr = buf;\n\
    \    int ab = bytes.insert(buf);\n    assert(bytes.find_path(ptr) == ab && ab\
    \ != end);\n    char raw[] = {'a', 'b'};\n    assert(bytes.find_path(raw) == ab);\n\
    \n    Trie<trans::Hash<long long>> sparse;\n    std::istringstream stream(\"1\
    \ -2 0\");\n    int v = sparse.insert(std::views::istream<int>(stream));\n   \
    \ assert(sparse.find_path(std::array{1LL, -2LL, 0LL}) == v);\n\n    check<trans::Chars<\"\
    ATCG\">>({'A', 'T', 'C', 'G'});\n    check<trans::Ints<3>>({0, 1, 2});\n    check<trans::Hash<long\
    \ long>>({LLONG_MIN, 0, -1, 1LL << 45, LLONG_MAX});\n}\n\nint main() {\n    test();\n\
    \    int a, b;\n    if (std::cin >> a >> b) std::cout << a + b << '\\n';\n}\n"
  dependsOn:
  - assumption.hpp
  - String/Trie.hpp
  - Algebra/NullFunc.hpp
  - String/Automaton.hpp
  isVerificationFile: true
  path: test/0_custom/Trie.test.cpp
  requiredBy: []
  timestamp: '2027-01-02 02:25:40+08:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/0_custom/Trie.test.cpp
layout: document
redirect_from:
- /verify/test/0_custom/Trie.test.cpp
- /verify/test/0_custom/Trie.test.cpp.html
title: test/0_custom/Trie.test.cpp
---
