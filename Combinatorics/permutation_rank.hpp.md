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
    path: Combinatorics/Combination.hpp
    title: Combinatorics/Combination.hpp
  - icon: ':heavy_check_mark:'
    path: DataStructure/BIT.hpp
    title: Binary Indexed Tree (BIT)
  - icon: ':heavy_check_mark:'
    path: DataStructure/Discretization.hpp
    title: Discretization
  - icon: ':question:'
    path: Numeric/internal_math.hpp
    title: Numeric/internal_math.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Combinatorics/permutation_rank.hpp\"\n\n#line 2 \"Combinatorics/Combination.hpp\"\
    \n\n#line 2 \"Numeric/internal_math.hpp\"\n// Reference: Atcoder Library https://github.com/atcoder/ac-library\n\
    \n#ifdef _MSC_VER\n#include <intrin.h>\n#endif\n\nnamespace internal {\nconstexpr\
    \ long long safe_mod(long long x, long long m) {\n    x %= m;\n    if (x < 0)\
    \ x += m;\n    return x;\n}\nconstexpr long long pow_mod_constexpr(long long x,\
    \ long long n, int m) {\n    if (m == 1) return 0;\n    unsigned int _m = (unsigned\
    \ int)(m);\n    unsigned long long r = 1;\n    unsigned long long y = safe_mod(x,\
    \ m);\n    while (n) {\n        if (n & 1) r = (r * y) % _m;\n        y = (y *\
    \ y) % _m;\n        n >>= 1;\n    }\n    return r;\n}\nconstexpr bool is_prime_constexpr(int\
    \ n) {\n    if (n <= 1) return false;\n    if (n == 2 || n == 7 || n == 61) return\
    \ true;\n    if (n % 2 == 0) return false;\n    long long d = n - 1;\n    while\
    \ (d % 2 == 0) d /= 2;\n    constexpr long long bases[3] = {2, 7, 61};\n    for\
    \ (long long a : bases) {\n        long long t = d;\n        long long y = pow_mod_constexpr(a,\
    \ t, n);\n        while (t != n - 1 && y != 1 && y != n - 1)\n            y =\
    \ y * y % n, t <<= 1;\n        if (y != n - 1 && t % 2 == 0)\n            return\
    \ false;\n    }\n    return true;\n}\ntemplate <int n> constexpr bool is_prime\
    \ = is_prime_constexpr(n);\nconstexpr std::pair<long long, long long> inv_gcd(long\
    \ long a, long long b) {\n    a = safe_mod(a, b);\n    if (a == 0) return {b,\
    \ 0};\n    long long s = b, t = a, m0 = 0, m1 = 1;\n    while (t) {\n        long\
    \ long u = s / t;\n        s -= t * u, m0 -= m1 * u;\n        auto tmp = s;\n\
    \        s = t, t = tmp, tmp = m0, m0 = m1, m1 = tmp;\n    }\n    if (m0 < 0)\
    \ m0 += b / s;\n    return {s, m0};\n}\n}  // namespace internal\n\nnamespace\
    \ internal {\n#ifndef _MSC_VER\n    template <class T>\n        using is_signed_int128\
    \ =\n        typename std::conditional<std::is_same<T, __int128_t>::value ||\n\
    \        std::is_same<T, __int128>::value,\n        std::true_type,\n        std::false_type>::type;\n\
    \    template <class T>\n        using is_unsigned_int128 =\n        typename\
    \ std::conditional<std::is_same<T, __uint128_t>::value ||\n        std::is_same<T,\
    \ unsigned __int128>::value,\n        std::true_type,\n        std::false_type>::type;\n\
    \    template <class T>\n        using make_unsigned_int128 =\n        typename\
    \ std::conditional<std::is_same<T, __int128_t>::value,\n                 __uint128_t,\n\
    \                 unsigned __int128>;\n    template <class T>\n        using is_integral\
    \ = typename std::conditional<std::is_integral<T>::value ||\n        is_signed_int128<T>::value\
    \ ||\n        is_unsigned_int128<T>::value,\n        std::true_type,\n       \
    \ std::false_type>::type;\n    template <class T>\n        using is_signed_int\
    \ = typename std::conditional<(is_integral<T>::value &&\n                std::is_signed<T>::value)\
    \ ||\n        is_signed_int128<T>::value,\n        std::true_type,\n        std::false_type>::type;\n\
    \    template <class T>\n        using is_unsigned_int =\n        typename std::conditional<(is_integral<T>::value\
    \ &&\n                std::is_unsigned<T>::value) ||\n        is_unsigned_int128<T>::value,\n\
    \        std::true_type,\n        std::false_type>::type;\n    template <class\
    \ T>\n        using to_unsigned = typename std::conditional<\n        is_signed_int128<T>::value,\n\
    \        make_unsigned_int128<T>,\n        typename std::conditional<std::is_signed<T>::value,\n\
    \        std::make_unsigned<T>,\n        std::common_type<T>>::type>::type;\n\
    #else\n    template <class T> using is_integral = typename std::is_integral<T>;\n\
    \    template <class T>\n        using is_signed_int =\n        typename std::conditional<is_integral<T>::value\
    \ && std::is_signed<T>::value,\n                 std::true_type,\n           \
    \      std::false_type>::type;\n    template <class T>\n        using is_unsigned_int\
    \ =\n        typename std::conditional<is_integral<T>::value &&\n        std::is_unsigned<T>::value,\n\
    \        std::true_type,\n        std::false_type>::type;\n    template <class\
    \ T>\n        using to_unsigned = typename std::conditional<is_signed_int<T>::value,\n\
    \              std::make_unsigned<T>,\n              std::common_type<T>>::type;\n\
    #endif\n    template <class T> using is_signed_int_t = std::enable_if_t<is_signed_int<T>::value>;\n\
    \    template <class T> using is_unsigned_int_t = std::enable_if_t<is_unsigned_int<T>::value>;\n\
    \    template <class T> using to_unsigned_t = typename to_unsigned<T>::type;\n\
    \    struct modint_base {};\n    struct static_modint_base : modint_base {};\n\
    \    template <class T> using is_modint = std::is_base_of<modint_base, T>;\n \
    \   template <class T> using is_modint_t = std::enable_if_t<is_modint<T>::value>;\n\
    }  // namespace internal\n#line 4 \"Combinatorics/Combination.hpp\"\n\ntemplate<class\
    \ T>\nrequires std::derived_from<T, internal::modint_base>\nclass Combination\
    \ {\n    inline static int N = 1;\npublic:\n    inline static std::vector<T> fac\
    \ = {T(1)};\n    inline static std::vector<T> ifac = {T(1)};\n    Combination(int\
    \ n) { ensure_upper_bound(n); }\n    Combination(int n, T v) { \n        N = 1;\n\
    \        std::vector<T>(n, v.raw(1)).swap(fac);\n        std::vector<T>(n, v.raw(1)).swap(ifac);\n\
    \        ensure_upper_bound(n);\n    }\n    T C(int n, int m) {\n        if (n\
    \ < m || m < 0) return 0;\n        return fac[n] * ifac[m] * ifac[n - m];\n  \
    \  }\n    T invC(int n, int m) {\n        assert(n >= m && m >= 0);\n        return\
    \ ifac[n] * fac[m] * fac[n - m];\n    }\n    T P(int n, int m) {\n        if (n\
    \ < m) return 0;\n        return fac[n] * ifac[n - m];\n    }\n    T H(int n,\
    \ int m) {\n        return C(n + m - 1, m);\n    }\n    // a - b <= k and all\
    \ non-empty proper prefix have a - b < k\n    T extend_catalan(int a, int b, int\
    \ k) {\n        if (a - b == k) return C(a + b - 1, a - 1) - C(a + b - 1, b +\
    \ k);\n        return C(a + b, a) - C(a + b, b + k); \n    }\n    void ensure_upper_bound(int\
    \ n) {\n        if (N >= n) return;\n        fac.resize(n), ifac.resize(n);\n\
    \        for (int i = N; i < n; ++i)\n            fac[i] = fac[i - 1] * i;\n \
    \       ifac.back() = fac.back().inv();\n        for (int i = n - 2; i >= N; --i)\n\
    \            ifac[i] = ifac[i + 1] * (i + 1);\n        N = n;\n    }\n};\nnamespace\
    \ CombFunc {\ntemplate<class T>\nstd::vector<T> power(T base, int n) {\n    std::vector<T>\
    \ res(n + 1, 1);\n    for (int i = 1; i <= n; ++i)\n        res[i] = res[i - 1]\
    \ * base;\n    return res;\n}\ntemplate<class T>\nstd::vector<T> ipower(T base,\
    \ int n) {\n    return power(base.inv(), n);\n}\ntemplate<class T>\nstd::vector<T>\
    \ linear_inverse(int n) {\n    std::vector<T> res(n + 1, 1);\n    int MOD = T().mod();\n\
    \    for (int i = 2; i <= n; ++i) {\n        res[i] = res[MOD % i] * (MOD - MOD\
    \ / i); \n    }\n    return res;\n}\n}\n#line 2 \"DataStructure/BIT.hpp\"\n\n\
    #line 2 \"Algebra/Monoid/concept.hpp\"\n\n#line 2 \"Algebra/ValidOperation.hpp\"\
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
    \ntemplate<typename T>\nconcept isCommutativeMonoid = isMonoid<T>;\n#line 5 \"\
    DataStructure/BIT.hpp\"\n\ntemplate<class T>\nrequires isCommutativeMonoid<T>\n\
    class BIT { // 0-base\npublic:\n    int n;\n    T total_;\n    std::vector<T>\
    \ bit;\n    BIT(int _n = 0) : n(_n), total_(), bit(n + 1) {}\n    BIT(const std::ranges::range\
    \ auto &arr) : n(std::ranges::distance(arr)), total_(std::accumulate(arr.begin(),\
    \ arr.end(), T())), bit(n + 1) {\n        for (int x = 1; x <= n; ++x) {\n   \
    \         bit[x] = arr[x - 1];\n            int y = x - (x & -x);\n          \
    \  for (int i = x - 1; i > y; i -= i & -i)\n                bit[x] = bit[x] +\
    \ bit[i];\n        }\n    }\n    void modify(int x, T v) {\n        total_ = total_\
    \ + v;\n        for (++x; x <= n; x += x & -x)\n            bit[x] = bit[x] +\
    \ v;\n    }\n    T prefix(int x) {\n        T res = T();\n        for (++x; x;\
    \ x -= x & -x)\n            res = res + bit[x];\n        return res;\n    }\n\
    \    T suffix(int x) requires Subtractable<T, T> {\n        return total_ - prefix(x\
    \ - 1);\n    }\n    T range(int l, int r) requires Subtractable<T, T> { // [l,\
    \ r)\n        if (l >= r) return T();\n        T res = prefix(r - 1) - prefix(l\
    \ - 1);\n        return res;\n    }\n    int kth(int k) { // 0-base query\n  \
    \      assert((n & (n - 1)) == 0);\n        ++k;\n        int res = 0;\n     \
    \   for (int i = n >> 1; i >= 1; i >>= 1) {\n            if (bit[res + i] < k)\n\
    \                k -= bit[res += i];\n        }\n        return res;\n    }\n\
    \    T total() {\n        return total_;\n    }\n};\n#line 2 \"DataStructure/Discretization.hpp\"\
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
    \ x) - this->begin();\n    }\n};\n#line 6 \"Combinatorics/permutation_rank.hpp\"\
    \n\ntemplate<typename T, bool map_cnt = false, typename E = int>\nT permutation_rank(const\
    \ std::vector<E> &vec) {\n    if (vec.empty()) return T(0);\n    if constexpr\
    \ (map_cnt) {\n        Discretization<E> values(vec.begin(), vec.end());\n   \
    \     values.build();\n        std::vector<int> ids;\n        ids.reserve(vec.size());\n\
    \        for (const E &v : vec) ids.push_back(values.idx(v));\n        return\
    \ permutation_rank<T>(ids);\n    }\n    else {\n        assert(vec.size() < static_cast<std::size_t>(T::mod()));\n\
    \        assert(std::ranges::min(vec) >= 0);\n        Combination<T> comb(vec.size()\
    \ + 1);\n        std::vector<int> cnt(static_cast<std::size_t>(std::ranges::max(vec))\
    \ + 1);\n        for (const E &v : vec) ++cnt[v];\n        T dom = 1, res = 0;\n\
    \        for (int c : cnt) dom *= comb.ifac[c];\n        BIT<int> bit(cnt);\n\
    \        for (int i = 0; i < int(vec.size()); ++i) {\n            int v = vec[i];\n\
    \            res += comb.fac[vec.size() - i - 1] * dom * bit.prefix(v - 1);\n\
    \            dom *= cnt[v]--;\n            bit.modify(v, -1);\n        }\n   \
    \     return res;\n    }\n}\n"
  code: "#pragma once\n\n#include \"Combinatorics/Combination.hpp\"\n#include \"DataStructure/BIT.hpp\"\
    \n#include \"DataStructure/Discretization.hpp\"\n\ntemplate<typename T, bool map_cnt\
    \ = false, typename E = int>\nT permutation_rank(const std::vector<E> &vec) {\n\
    \    if (vec.empty()) return T(0);\n    if constexpr (map_cnt) {\n        Discretization<E>\
    \ values(vec.begin(), vec.end());\n        values.build();\n        std::vector<int>\
    \ ids;\n        ids.reserve(vec.size());\n        for (const E &v : vec) ids.push_back(values.idx(v));\n\
    \        return permutation_rank<T>(ids);\n    }\n    else {\n        assert(vec.size()\
    \ < static_cast<std::size_t>(T::mod()));\n        assert(std::ranges::min(vec)\
    \ >= 0);\n        Combination<T> comb(vec.size() + 1);\n        std::vector<int>\
    \ cnt(static_cast<std::size_t>(std::ranges::max(vec)) + 1);\n        for (const\
    \ E &v : vec) ++cnt[v];\n        T dom = 1, res = 0;\n        for (int c : cnt)\
    \ dom *= comb.ifac[c];\n        BIT<int> bit(cnt);\n        for (int i = 0; i\
    \ < int(vec.size()); ++i) {\n            int v = vec[i];\n            res += comb.fac[vec.size()\
    \ - i - 1] * dom * bit.prefix(v - 1);\n            dom *= cnt[v]--;\n        \
    \    bit.modify(v, -1);\n        }\n        return res;\n    }\n}\n"
  dependsOn:
  - Combinatorics/Combination.hpp
  - Numeric/internal_math.hpp
  - DataStructure/BIT.hpp
  - Algebra/Monoid/concept.hpp
  - Algebra/ValidOperation.hpp
  - DataStructure/Discretization.hpp
  isVerificationFile: false
  path: Combinatorics/permutation_rank.hpp
  requiredBy: []
  timestamp: '2026-12-17 01:23:19+08:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: Combinatorics/permutation_rank.hpp
layout: document
redirect_from:
- /library/Combinatorics/permutation_rank.hpp
- /library/Combinatorics/permutation_rank.hpp.html
title: Combinatorics/permutation_rank.hpp
---
