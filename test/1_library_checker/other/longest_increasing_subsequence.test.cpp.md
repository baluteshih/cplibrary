---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Algebra/Monoid/concept.hpp
    title: Algebra/Monoid/concept.hpp
  - icon: ':heavy_check_mark:'
    path: Algebra/Monoid/max_v.hpp
    title: Algebra/Monoid/max_v.hpp
  - icon: ':heavy_check_mark:'
    path: Algebra/ValidOperation.hpp
    title: Algebra/ValidOperation.hpp
  - icon: ':heavy_check_mark:'
    path: Algebra/infinity.hpp
    title: Algebra/infinity.hpp
  - icon: ':heavy_check_mark:'
    path: DataStructure/BIT.hpp
    title: Binary Indexed Tree (BIT)
  - icon: ':heavy_check_mark:'
    path: DataStructure/Discretization.hpp
    title: Discretization
  - icon: ':heavy_check_mark:'
    path: Sequence/longest_increasing_subsequence.hpp
    title: Sequence/longest_increasing_subsequence.hpp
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
    PROBLEM: https://judge.yosupo.jp/problem/longest_increasing_subsequence
    links:
    - https://judge.yosupo.jp/problem/longest_increasing_subsequence
  bundledCode: "#line 1 \"test/1_library_checker/other/longest_increasing_subsequence.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/longest_increasing_subsequence\"\
    \n#line 2 \"assumption.hpp\"\n\n#include <cassert>\n#include <bits/stdc++.h>\n\
    #line 3 \"test/1_library_checker/other/longest_increasing_subsequence.test.cpp\"\
    \n\n#line 2 \"Sequence/longest_increasing_subsequence.hpp\"\n\n#line 2 \"DataStructure/Discretization.hpp\"\
    \n\ntemplate<typename T>\nclass Discretization : public std::vector<T> {\npublic:\n\
    \    using std::vector<T>::vector;\n    virtual void build() {\n        std::ranges::sort(*this);\n\
    \        auto [first, last] = std::ranges::unique(*this);\n        this->erase(first,\
    \ last);\n    }\n    int idx(T x) {\n        auto it = std::ranges::lower_bound(*this,\
    \ x);\n        if (it == this->end() || *it != x) return -1;\n        return it\
    \ - this->begin();\n    }\n    int safe_idx(T x) {\n        int res = idx(x);\n\
    \        assert(res != -1);\n        return res;\n    }\n    int left_close(T\
    \ x) {\n        return std::ranges::lower_bound(*this, x) - this->begin();\n \
    \   }\n    int left_open(T x) {\n        return std::ranges::upper_bound(*this,\
    \ x) - this->begin() - 1;\n    }\n    int right_close(T x) {\n        return std::ranges::upper_bound(*this,\
    \ x) - this->begin() - 1;\n    }\n    int right_open(T x) {\n        return std::ranges::lower_bound(*this,\
    \ x) - this->begin();\n    }\n};\n#line 2 \"DataStructure/BIT.hpp\"\n\n#line 2\
    \ \"Algebra/Monoid/concept.hpp\"\n\n#line 2 \"Algebra/ValidOperation.hpp\"\n\n\
    template <typename A, typename B>\nconcept Addable = !std::is_void_v<A> && !std::is_void_v<B>\
    \ && requires(A a, B b) { a + b; };\n\ntemplate <typename A, typename B>\nconcept\
    \ Subtractable = !std::is_void_v<A> && !std::is_void_v<B> && requires(A a, B b)\
    \ { a - b; };\n\ntemplate <typename A, typename B>\nconcept Multiplicable = !std::is_void_v<A>\
    \ && !std::is_void_v<B> && requires(A a, B b) { a * b; };\n\ntemplate <typename\
    \ A, typename B>\nconcept AssignAddable = !std::is_void_v<A> && !std::is_void_v<B>\
    \ && requires(A a, B b) { a += b; };\n\ntemplate <typename A, typename B>\nconcept\
    \ AssignSubtractable = !std::is_void_v<A> && !std::is_void_v<B> && requires(A\
    \ a, B b) { a -= b; };\n#line 4 \"Algebra/Monoid/concept.hpp\"\n\ntemplate<typename\
    \ T>\nconcept isMonoid = Addable<T, T> && std::default_initializable<T>;\n\ntemplate<typename\
    \ T>\nconcept isCommutativeMonoid = isMonoid<T>;\n#line 5 \"DataStructure/BIT.hpp\"\
    \n\ntemplate<class T>\nrequires isCommutativeMonoid<T>\nclass BIT { // 0-base\n\
    public:\n    int n;\n    T total_;\n    std::vector<T> bit;\n    BIT(int _n =\
    \ 0) : n(_n), total_(), bit(n + 1) {}\n    BIT(const std::ranges::range auto &arr)\
    \ : n(std::ranges::distance(arr)), total_(std::accumulate(arr.begin(), arr.end(),\
    \ T())), bit(n + 1) {\n        for (int x = 1; x <= n; ++x) {\n            bit[x]\
    \ = arr[x - 1];\n            int y = x - (x & -x);\n            for (int i = x\
    \ - 1; i > y; i -= i & -i)\n                bit[x] = bit[x] + bit[i];\n      \
    \  }\n    }\n    void modify(int x, T v) {\n        total_ = total_ + v;\n   \
    \     for (++x; x <= n; x += x & -x)\n            bit[x] = bit[x] + v;\n    }\n\
    \    T prefix(int x) {\n        T res = T();\n        for (++x; x; x -= x & -x)\n\
    \            res = res + bit[x];\n        return res;\n    }\n    T suffix(int\
    \ x) requires Subtractable<T, T> {\n        return total_ - prefix(x - 1);\n \
    \   }\n    T range(int l, int r) requires Subtractable<T, T> { // [l, r)\n   \
    \     if (l >= r) return T();\n        T res = prefix(r - 1) - prefix(l - 1);\n\
    \        return res;\n    }\n    int kth(int k) { // 0-base query\n        assert((n\
    \ & (n - 1)) == 0);\n        ++k;\n        int res = 0;\n        for (int i =\
    \ n >> 1; i >= 1; i >>= 1) {\n            if (bit[res + i] < k)\n            \
    \    k -= bit[res += i];\n        }\n        return res;\n    }\n    T total()\
    \ {\n        return total_;\n    }\n};\n#line 2 \"Algebra/Monoid/max_v.hpp\"\n\
    \n#line 2 \"Algebra/infinity.hpp\"\n\ntemplate<typename T>\nstruct infinity_traits\
    \ {\n    template<bool positive>\n    static constexpr T value() {\n        static_assert(std::numeric_limits<T>::is_specialized);\n\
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
    }\n#line 4 \"Algebra/Monoid/max_v.hpp\"\n\ntemplate<typename T, auto neginf =\
    \ negative_infinity<T>>\nstruct max_v {\n    T val;\n    max_v(T _val = [] {\n\
    \        if constexpr (std::is_invocable_v<decltype(neginf)>) return neginf();\n\
    \        else return T(neginf);\n    }()): val(_val) {}\n    max_v operator+(const\
    \ max_v &rhs) const {\n        return max_v(std::max(val, rhs.val));\n    }\n\
    \    friend std::ostream& operator<<(std::ostream& os, const max_v &v) {\n   \
    \     os << v.val;\n        return os;\n    }\n    friend std::istream& operator>>(std::istream&\
    \ is, max_v &v) {\n        is >> v.val;\n        return is;\n    }\n};\n#line\
    \ 6 \"Sequence/longest_increasing_subsequence.hpp\"\n\ntemplate<bool strict =\
    \ true, typename T = int>\nstd::vector<int> longest_increasing_subsequence(const\
    \ std::vector<T> &arr) {\n    if (arr.empty()) return {};\n    Discretization<T>\
    \ val(arr.begin(), arr.end());\n    val.build();\n    BIT<max_v<std::pair<int,\
    \ int>>> bit(val.size());\n    std::vector<int> dp(arr.size()), tr(arr.size());\n\
    \    for (int i = 0; i < int(arr.size()); ++i) {\n        int cur = val.idx(arr[i]);\n\
    \        auto [v, idx] = bit.prefix(cur - strict).val;\n        if (v <= 0) dp[i]\
    \ = 1, tr[i] = -1;\n        else dp[i] = v + 1, tr[i] = idx;\n        bit.modify(cur,\
    \ std::make_pair(dp[i], i));\n    }\n    std::vector<int> res;\n    for (int mx\
    \ = std::ranges::max_element(dp) - dp.begin(); mx != -1; mx = tr[mx])\n      \
    \  res.push_back(mx);\n    std::ranges::reverse(res);\n    return res;\n}\n#line\
    \ 5 \"test/1_library_checker/other/longest_increasing_subsequence.test.cpp\"\n\
    \nint main() {\n    std::ios::sync_with_stdio(0), std::cin.tie(0);\n    int n;\n\
    \    std::cin >> n;\n    std::vector<int> arr(n);\n    for (int &i : arr) std::cin\
    \ >> i;\n    auto ans = longest_increasing_subsequence(arr);\n    std::cout <<\
    \ ans.size() << \"\\n\";\n    for (int i = 0; i < int(ans.size()); ++i)\n    \
    \    std::cout << ans[i] << \" \\n\"[i + 1 == int(ans.size())]; \n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/longest_increasing_subsequence\"\
    \n#include \"assumption.hpp\"\n\n#include \"Sequence/longest_increasing_subsequence.hpp\"\
    \n\nint main() {\n    std::ios::sync_with_stdio(0), std::cin.tie(0);\n    int\
    \ n;\n    std::cin >> n;\n    std::vector<int> arr(n);\n    for (int &i : arr)\
    \ std::cin >> i;\n    auto ans = longest_increasing_subsequence(arr);\n    std::cout\
    \ << ans.size() << \"\\n\";\n    for (int i = 0; i < int(ans.size()); ++i)\n \
    \       std::cout << ans[i] << \" \\n\"[i + 1 == int(ans.size())]; \n}\n"
  dependsOn:
  - assumption.hpp
  - Sequence/longest_increasing_subsequence.hpp
  - DataStructure/Discretization.hpp
  - DataStructure/BIT.hpp
  - Algebra/Monoid/concept.hpp
  - Algebra/ValidOperation.hpp
  - Algebra/Monoid/max_v.hpp
  - Algebra/infinity.hpp
  isVerificationFile: true
  path: test/1_library_checker/other/longest_increasing_subsequence.test.cpp
  requiredBy: []
  timestamp: '2026-12-17 01:10:42+08:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/1_library_checker/other/longest_increasing_subsequence.test.cpp
layout: document
redirect_from:
- /verify/test/1_library_checker/other/longest_increasing_subsequence.test.cpp
- /verify/test/1_library_checker/other/longest_increasing_subsequence.test.cpp.html
title: test/1_library_checker/other/longest_increasing_subsequence.test.cpp
---
