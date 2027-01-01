---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Algebra/Acted_Monoid/min_v-add.hpp
    title: Algebra/Acted_Monoid/min_v-add.hpp
  - icon: ':heavy_check_mark:'
    path: Algebra/Monoid/min_v.hpp
    title: Algebra/Monoid/min_v.hpp
  - icon: ':heavy_check_mark:'
    path: Algebra/Tag/add_tag.hpp
    title: Algebra/Tag/add_tag.hpp
  - icon: ':question:'
    path: Algebra/ValidOperation.hpp
    title: Algebra/ValidOperation.hpp
  - icon: ':heavy_check_mark:'
    path: Algebra/infinity.hpp
    title: Algebra/infinity.hpp
  - icon: ':heavy_check_mark:'
    path: DataStructure/SqrtDecomposition.hpp
    title: Square Root Decomposition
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
    PROBLEM: https://judge.yosupo.jp/problem/range_add_range_min
    links:
    - https://judge.yosupo.jp/problem/range_add_range_min
  bundledCode: "#line 1 \"test/1_library_checker/data_structure/range_add_range_min_sqrt.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/range_add_range_min\"\n#line\
    \ 2 \"assumption.hpp\"\n\n#include <cassert>\n#include <bits/stdc++.h>\n#line\
    \ 3 \"test/1_library_checker/data_structure/range_add_range_min_sqrt.test.cpp\"\
    \n\n#line 2 \"DataStructure/SqrtDecomposition.hpp\"\n\n#line 8 \"DataStructure/SqrtDecomposition.hpp\"\
    \n\nclass SqrtDecomposition {\n    std::vector<int> cut, id;\npublic:\n    explicit\
    \ SqrtDecomposition(std::vector<int> cuts) : cut(std::move(cuts)) {\n        assert(!cut.empty()\
    \ && cut.front() == 0 && cut.back() >= 0);\n        id.reserve(std::size_t(cut.back())\
    \ + 1);\n        for (int b = 0; b < block_count(); ++b) {\n            assert(cut[b]\
    \ < cut[b + 1]);\n            id.resize(cut[b + 1], b);\n        }\n        id.push_back(block_count());\
    \ // id[n] is the one-past-the-end block.\n    }\n    static SqrtDecomposition\
    \ uniform(int n, int len) {\n        assert(n >= 0 && len > 0);\n        std::vector<int>\
    \ cuts{0};\n        while (cuts.back() < n)\n            cuts.push_back(cuts.back()\
    \ + std::min(len, n - cuts.back()));\n        return SqrtDecomposition(std::move(cuts));\n\
    \    }\n    // g is the cost of processing a whole block relative to one element.\n\
    \    static SqrtDecomposition triangular(int n, double g = 1) {\n        assert(n\
    \ >= 0 && g > 0 && std::isfinite(g));\n        if (n == 0) return SqrtDecomposition({0});\n\
    \        // Scale the weights 1, 2, ..., 2, 1 to sum to n and round the boundaries.\n\
    \        double target = std::round(2 * std::sqrt(n / g)) - 1;\n        int m\
    \ = int(std::clamp(target, 1.0, double(n)));\n        long long total = ((m +\
    \ 1LL) / 2) * ((m + 2LL) / 2), prefix = 0;\n        std::vector<int> cuts{0};\n\
    \        for (int b = 0; b < m; ++b) {\n            prefix += std::min(b + 1,\
    \ m - b);\n            int x = int(std::round(double(prefix) * n / double(total)));\n\
    \            if (x != cuts.back()) cuts.push_back(x);\n        }\n        return\
    \ SqrtDecomposition(std::move(cuts));\n    }\n    int block_count() const { return\
    \ int(cut.size() - 1); }\n    int block_id(int i) const {\n        assert(0 <=\
    \ i && i < cut.back());\n        return id[i];\n    }\n    std::pair<int, int>\
    \ block_range(int b) const {\n        assert(0 <= b && b < block_count());\n \
    \       return {cut[b], cut[b + 1]};\n    }\n    // Visit [l, r) from left to\
    \ right. partial(b, L, R) uses global indices.\n    template<class Full, class\
    \ Partial>\n    void work_range(int l, int r, Full &&full, Partial &&partial)\
    \ const {\n        assert(0 <= l && l <= r && r <= cut.back());\n        if (l\
    \ == r) return;\n        int a = id[l], b = id[r];\n        if (l != cut[a]) {\n\
    \            partial(a, l, std::min(r, cut[a + 1]));\n            if (a == b)\
    \ return;\n            ++a;\n        }\n        for (; a < b; ++a) full(a);\n\
    \        if (r != cut[b]) partial(b, cut[b], r);\n    }\n};\n#line 2 \"Algebra/Acted_Monoid/min_v-add.hpp\"\
    \n\n#line 2 \"Algebra/Monoid/min_v.hpp\"\n\n#line 2 \"Algebra/infinity.hpp\"\n\
    \ntemplate<typename T>\nstruct infinity_traits {\n    template<bool positive>\n\
    \    static constexpr T value() {\n        static_assert(std::numeric_limits<T>::is_specialized);\n\
    \        if constexpr (std::is_same_v<T, bool>)\n            return positive;\n\
    \        else if constexpr (std::numeric_limits<T>::has_infinity)\n          \
    \  return positive ? std::numeric_limits<T>::infinity() : -std::numeric_limits<T>::infinity();\n\
    \        else if constexpr (positive)\n            return std::numeric_limits<T>::max()\
    \ / 2;\n        else\n            return std::numeric_limits<T>::lowest() / 2;\n\
    \    }\n};\n\ntemplate<typename T>\nrequires requires { std::tuple_size<T>::value;\
    \ }\nstruct infinity_traits<T> {\n    template<bool positive>\n    static constexpr\
    \ T value() {\n        return []<std::size_t... I>(std::index_sequence<I...>)\
    \ {\n            return T{infinity_traits<std::tuple_element_t<I, T>>::template\
    \ value<positive>()...};\n        }(std::make_index_sequence<std::tuple_size_v<T>>{});\n\
    \    }\n};\n\ntemplate<typename T>\nconstexpr T negative_infinity() {\n    return\
    \ infinity_traits<T>::template value<false>();\n}\n\ntemplate<typename T>\nconstexpr\
    \ T positive_infinity() {\n    return infinity_traits<T>::template value<true>();\n\
    }\n#line 4 \"Algebra/Monoid/min_v.hpp\"\n\ntemplate<typename T, auto inf = positive_infinity<T>>\n\
    struct min_v {\n    T val;\n    min_v(T _val = [] {\n        if constexpr (std::is_invocable_v<decltype(inf)>)\
    \ return inf();\n        else return T(inf);\n    }()): val(_val) {}\n    min_v\
    \ operator+(const min_v &rhs) const {\n        return min_v(std::min(val, rhs.val));\n\
    \    }\n    friend std::ostream& operator<<(std::ostream& os, const min_v &v)\
    \ {\n        os << v.val;\n        return os;\n    }\n    friend std::istream&\
    \ operator>>(std::istream& is, min_v &v) {\n        is >> v.val;\n        return\
    \ is;\n    }\n};\n#line 2 \"Algebra/Tag/add_tag.hpp\"\n\ntemplate<typename T>\n\
    struct add_tag {\n    T a;\n    add_tag(T _a = 0): a(_a) {}\n    add_tag& operator+=(const\
    \ add_tag &rhs) {\n        a += rhs.a;\n        return *this;\n    }\n    add_tag\
    \ operator-() const {\n        return add_tag(-a);\n    }\n    friend std::ostream&\
    \ operator<<(std::ostream& os, const add_tag &v) {\n        os << v.a;\n     \
    \   return os;\n    }\n};\n#line 2 \"Algebra/ValidOperation.hpp\"\n\ntemplate\
    \ <typename A, typename B>\nconcept Addable = !std::is_void_v<A> && !std::is_void_v<B>\
    \ && requires(A a, B b) { a + b; };\n\ntemplate <typename A, typename B>\nconcept\
    \ Subtractable = !std::is_void_v<A> && !std::is_void_v<B> && requires(A a, B b)\
    \ { a - b; };\n\ntemplate <typename A, typename B>\nconcept Multiplicable = !std::is_void_v<A>\
    \ && !std::is_void_v<B> && requires(A a, B b) { a * b; };\n\ntemplate <typename\
    \ A, typename B>\nconcept AssignAddable = !std::is_void_v<A> && !std::is_void_v<B>\
    \ && requires(A a, B b) { a += b; };\n\ntemplate <typename A, typename B>\nconcept\
    \ AssignSubtractable = !std::is_void_v<A> && !std::is_void_v<B> && requires(A\
    \ a, B b) { a -= b; };\n#line 6 \"Algebra/Acted_Monoid/min_v-add.hpp\"\n\ntemplate<typename\
    \ T, typename U, auto inf = positive_infinity<T>>\nmin_v<T, inf>& operator+=(min_v<T,\
    \ inf> &lhs, const add_tag<U> &rhs) {\n    lhs.val += rhs.a;\n    return lhs;\n\
    }\n\ntemplate<typename T, typename U, auto inf = positive_infinity<T>>\nmin_v<T,\
    \ inf>& operator-=(min_v<T, inf> &lhs, const add_tag<U> &rhs) requires (AssignSubtractable<T,\
    \ U>) {\n    lhs.val -= rhs.a;\n    return lhs;\n}\n#line 6 \"test/1_library_checker/data_structure/range_add_range_min_sqrt.test.cpp\"\
    \n\nint main() {\n    std::ios::sync_with_stdio(0), std::cin.tie(0);\n    int\
    \ n, q;\n    std::cin >> n >> q;\n    std::vector<min_v<long long>> arr(n);\n\
    \    for (auto &v : arr)\n        std::cin >> v;\n    auto sq = SqrtDecomposition::triangular(n);\n\
    \    std::vector<add_tag<long long>> lazy(sq.block_count());\n    std::vector<min_v<long\
    \ long>> ans(sq.block_count());\n\n    auto rebuild = [&](int b) {\n        auto\
    \ [l, r] = sq.block_range(b);\n        ans[b] = std::accumulate(arr.begin() +\
    \ l, arr.begin() + r, min_v<long long>());\n        ans[b] += lazy[b];\n    };\n\
    \n    for (int b = 0; b < sq.block_count(); ++b)\n        rebuild(b);\n\n    while\
    \ (q--) {\n        int type, l, r;\n        std::cin >> type >> l >> r;\n    \
    \    if (type == 0) {\n            add_tag<long long> x;\n            std::cin\
    \ >> x.a;\n            sq.work_range(l, r, [&](int b) {\n                ans[b]\
    \ += x;\n                lazy[b] += x;\n            }, [&](int b, int L, int R)\
    \ {\n                for (int i = L; i < R; ++i)\n                    arr[i] +=\
    \ x;\n                rebuild(b);\n            });\n        }\n        else {\n\
    \            min_v<long long> val = min_v<long long>();\n            sq.work_range(l,\
    \ r, [&](int b) {\n                val = val + ans[b];\n            }, [&](int\
    \ b, int L, int R) {\n                auto part = std::accumulate(arr.begin()\
    \ + L, arr.begin() + R, min_v<long long>());\n                part += lazy[b];\n\
    \                val = val + part;\n            });\n            std::cout <<\
    \ val << \"\\n\";\n        }\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/range_add_range_min\"\n\
    #include \"assumption.hpp\"\n\n#include \"DataStructure/SqrtDecomposition.hpp\"\
    \n#include \"Algebra/Acted_Monoid/min_v-add.hpp\"\n\nint main() {\n    std::ios::sync_with_stdio(0),\
    \ std::cin.tie(0);\n    int n, q;\n    std::cin >> n >> q;\n    std::vector<min_v<long\
    \ long>> arr(n);\n    for (auto &v : arr)\n        std::cin >> v;\n    auto sq\
    \ = SqrtDecomposition::triangular(n);\n    std::vector<add_tag<long long>> lazy(sq.block_count());\n\
    \    std::vector<min_v<long long>> ans(sq.block_count());\n\n    auto rebuild\
    \ = [&](int b) {\n        auto [l, r] = sq.block_range(b);\n        ans[b] = std::accumulate(arr.begin()\
    \ + l, arr.begin() + r, min_v<long long>());\n        ans[b] += lazy[b];\n   \
    \ };\n\n    for (int b = 0; b < sq.block_count(); ++b)\n        rebuild(b);\n\n\
    \    while (q--) {\n        int type, l, r;\n        std::cin >> type >> l >>\
    \ r;\n        if (type == 0) {\n            add_tag<long long> x;\n          \
    \  std::cin >> x.a;\n            sq.work_range(l, r, [&](int b) {\n          \
    \      ans[b] += x;\n                lazy[b] += x;\n            }, [&](int b,\
    \ int L, int R) {\n                for (int i = L; i < R; ++i)\n             \
    \       arr[i] += x;\n                rebuild(b);\n            });\n        }\n\
    \        else {\n            min_v<long long> val = min_v<long long>();\n    \
    \        sq.work_range(l, r, [&](int b) {\n                val = val + ans[b];\n\
    \            }, [&](int b, int L, int R) {\n                auto part = std::accumulate(arr.begin()\
    \ + L, arr.begin() + R, min_v<long long>());\n                part += lazy[b];\n\
    \                val = val + part;\n            });\n            std::cout <<\
    \ val << \"\\n\";\n        }\n    }\n}\n"
  dependsOn:
  - assumption.hpp
  - DataStructure/SqrtDecomposition.hpp
  - Algebra/Acted_Monoid/min_v-add.hpp
  - Algebra/Monoid/min_v.hpp
  - Algebra/infinity.hpp
  - Algebra/Tag/add_tag.hpp
  - Algebra/ValidOperation.hpp
  isVerificationFile: true
  path: test/1_library_checker/data_structure/range_add_range_min_sqrt.test.cpp
  requiredBy: []
  timestamp: '2027-01-01 21:46:25+08:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/1_library_checker/data_structure/range_add_range_min_sqrt.test.cpp
layout: document
redirect_from:
- /verify/test/1_library_checker/data_structure/range_add_range_min_sqrt.test.cpp
- /verify/test/1_library_checker/data_structure/range_add_range_min_sqrt.test.cpp.html
title: test/1_library_checker/data_structure/range_add_range_min_sqrt.test.cpp
---
