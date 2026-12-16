---
data:
  _extendedDependsOn:
  - icon: ':question:'
    path: Numeric/Modint.hpp
    title: Numeric/Modint.hpp
  - icon: ':heavy_check_mark:'
    path: Numeric/barrett.hpp
    title: Numeric/barrett.hpp
  - icon: ':heavy_check_mark:'
    path: Numeric/crt.hpp
    title: Numeric/crt.hpp
  - icon: ':question:'
    path: Numeric/internal_math.hpp
    title: Numeric/internal_math.hpp
  - icon: ':heavy_check_mark:'
    path: Numeric/internal_primitive_root.hpp
    title: Numeric/internal_primitive_root.hpp
  - icon: ':heavy_check_mark:'
    path: Polynomial/NTT.hpp
    title: Polynomial/NTT.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/1_library_checker/biginteger/addition_of_big_integers.test.cpp
    title: test/1_library_checker/biginteger/addition_of_big_integers.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/1_library_checker/biginteger/division_of_big_integers.test.cpp
    title: test/1_library_checker/biginteger/division_of_big_integers.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/1_library_checker/biginteger/multiplication_of_big_integers.test.cpp
    title: test/1_library_checker/biginteger/multiplication_of_big_integers.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://maspypy.github.io/library/bigint/base.hpp
  bundledCode: "#line 2 \"Misc/BigInteger.hpp\"\n\n#line 2 \"Numeric/Modint.hpp\"\n\
    \n// Reference: Atcoder Library https://github.com/atcoder/ac-library\n#line 2\
    \ \"Numeric/internal_math.hpp\"\n// Reference: Atcoder Library https://github.com/atcoder/ac-library\n\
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
    }  // namespace internal\n#line 5 \"Numeric/Modint.hpp\"\n\ntemplate <int m, std::enable_if_t<(1\
    \ <= m)>* = nullptr>\nstruct static_modint : internal::static_modint_base {\n\
    \    using mint = static_modint;\n\n  public:\n    static constexpr int mod()\
    \ { return m; }\n    static mint raw(int v) {\n        mint x;\n        x._v =\
    \ v;\n        return x;\n    }\n\n    static_modint() : _v(0) {}\n    template\
    \ <class T, internal::is_signed_int_t<T>* = nullptr>\n    static_modint(T v) {\n\
    \        long long x = (long long)(v % (long long)(umod()));\n        if (x <\
    \ 0) x += umod();\n        _v = (unsigned int)(x);\n    }\n    template <class\
    \ T, internal::is_unsigned_int_t<T>* = nullptr>\n    static_modint(T v) {\n  \
    \      _v = (unsigned int)(v % umod());\n    }\n\n    unsigned int val() const\
    \ { return _v; }\n\n    mint& operator++() {\n        _v++;\n        if (_v ==\
    \ umod()) _v = 0;\n        return *this;\n    }\n    mint& operator--() {\n  \
    \      if (_v == 0) _v = umod();\n        _v--;\n        return *this;\n    }\n\
    \    mint operator++(int) {\n        mint result = *this;\n        ++*this;\n\
    \        return result;\n    }\n    mint operator--(int) {\n        mint result\
    \ = *this;\n        --*this;\n        return result;\n    }\n\n    mint& operator+=(const\
    \ mint& rhs) {\n        _v += rhs._v;\n        if (_v >= umod()) _v -= umod();\n\
    \        return *this;\n    }\n    mint& operator-=(const mint& rhs) {\n     \
    \   _v -= rhs._v;\n        if (_v >= umod()) _v += umod();\n        return *this;\n\
    \    }\n    mint& operator*=(const mint& rhs) {\n        unsigned long long z\
    \ = _v;\n        z *= rhs._v;\n        _v = (unsigned int)(z % umod());\n    \
    \    return *this;\n    }\n    mint& operator/=(const mint& rhs) { return *this\
    \ = *this * rhs.inv(); }\n\n    mint operator+() const { return *this; }\n   \
    \ mint operator-() const { return mint() - *this; }\n\n    mint pow(long long\
    \ n) const {\n        assert(0 <= n);\n        mint x = *this, r = 1;\n      \
    \  while (n) {\n            if (n & 1) r *= x;\n            x *= x;\n        \
    \    n >>= 1;\n        }\n        return r;\n    }\n    mint inv() const {\n \
    \       if (prime) {\n            assert(_v);\n            return pow(umod() -\
    \ 2);\n        } else {\n            auto eg = internal::inv_gcd(_v, m);\n   \
    \         assert(eg.first == 1);\n            return eg.second;\n        }\n \
    \   }\n\n    friend mint operator+(const mint& lhs, const mint& rhs) {\n     \
    \   return mint(lhs) += rhs;\n    }\n    friend mint operator-(const mint& lhs,\
    \ const mint& rhs) {\n        return mint(lhs) -= rhs;\n    }\n    friend mint\
    \ operator*(const mint& lhs, const mint& rhs) {\n        return mint(lhs) *= rhs;\n\
    \    }\n    friend mint operator/(const mint& lhs, const mint& rhs) {\n      \
    \  return mint(lhs) /= rhs;\n    }\n    friend bool operator==(const mint& lhs,\
    \ const mint& rhs) {\n        return lhs._v == rhs._v;\n    }\n    friend bool\
    \ operator!=(const mint& lhs, const mint& rhs) {\n        return lhs._v != rhs._v;\n\
    \    }\n    friend std::strong_ordering operator<=>(const mint& lhs, const mint&\
    \ rhs) {\n        return lhs._v <=> rhs._v;\n    }\n    friend std::ostream& operator<<(std::ostream&\
    \ os, const mint& v) {\n        os << v._v;\n        return os;\n    }\n    friend\
    \ std::istream& operator>>(std::istream& is, mint& v) {\n        long long x;\n\
    \        is >> x;\n        x %= (long long)(umod());\n        if (x < 0) x +=\
    \ umod();\n        v._v = (unsigned int)(x);\n        return is;\n    }\n\n  private:\n\
    \    unsigned int _v;\n    static constexpr unsigned int umod() { return m; }\n\
    \    static constexpr bool prime = internal::is_prime<m>;\n};\n\nusing modint998244353\
    \ = static_modint<998244353>;\nusing modint1000000007 = static_modint<1000000007>;\n\
    #line 2 \"Polynomial/NTT.hpp\"\n\n#line 2 \"Numeric/internal_primitive_root.hpp\"\
    \n\n#line 4 \"Numeric/internal_primitive_root.hpp\"\n\n// reference: Atcoder Library\
    \ https://github.com/atcoder/ac-library\n\nnamespace internal { \n// Compile time\
    \ primitive root\n// @param m must be prime\n// @return primitive root (and minimum\
    \ in now)\nconstexpr int primitive_root_constexpr(int m) {\n    if (m == 2) return\
    \ 1;\n    if (m == 167772161) return 3;\n    if (m == 469762049) return 3;\n \
    \   if (m == 754974721) return 11;\n    if (m == 998244353) return 3;\n    int\
    \ divs[20] = {};\n    divs[0] = 2;\n    int cnt = 1;\n    int x = (m - 1) / 2;\n\
    \    while (x % 2 == 0) x /= 2;\n    for (int i = 3; (long long)(i)*i <= x; i\
    \ += 2) {\n        if (x % i == 0) {\n            divs[cnt++] = i;\n         \
    \   while (x % i == 0) {\n                x /= i;\n            }\n        }\n\
    \    }\n    if (x > 1) {\n        divs[cnt++] = x;\n    }\n    for (int g = 2;;\
    \ g++) {\n        bool ok = true;\n        for (int i = 0; i < cnt; i++) {\n \
    \           if (pow_mod_constexpr(g, (m - 1) / divs[i], m) == 1) {\n         \
    \       ok = false;\n                break;\n            }\n        }\n      \
    \  if (ok) return g;\n    }\n}\ntemplate <int m> constexpr int primitive_root\
    \ = primitive_root_constexpr(m);\n}  // namespace internal\n#line 5 \"Polynomial/NTT.hpp\"\
    \n\ntemplate<typename T>\nrequires std::derived_from<T, internal::modint_base>\n\
    class NTT {\n    inline static int max_size = 1;\n    inline static std::vector<T>\
    \ w{1, T(1)};\n    inline static const T root = internal::primitive_root_constexpr(T::mod());\n\
    \    static void ensure_upper_bound(int n) {\n        if (max_size < n) {\n  \
    \          while (max_size < n) max_size <<= 1;\n            w.resize(max_size);\n\
    \            std::ranges::fill(w, 1);\n            T dw = root.pow((T::mod() -\
    \ 1) / max_size);\n            for (int s = max_size / 2; s; s >>= 1, dw *= dw)\
    \ {\n                w[s] = 1;\n                for (int j = 1; j < s; ++j) \n\
    \                    w[s + j] = w[s + j - 1] * dw;\n            }\n        }\n\
    \    }\npublic:\n    static constexpr int ntt_max_limit = []() {\n        unsigned\
    \ int m = T::mod() - 1;\n        int limit = 1;\n        while ((m & 1) == 0)\
    \ {\n            limit <<= 1;\n            m >>= 1;\n        }\n        return\
    \ limit;\n    }();\n    static void ntt(std::vector<T> &a, bool inv = false) {\
    \ //0 <= a[i] < P\n        assert(!a.empty() && a.size() <= size_t(ntt_max_limit));\n\
    \        int n = a.size();\n        assert(std::has_single_bit(static_cast<unsigned\
    \ int>(n)));\n        ensure_upper_bound(n);\n        for (int i = 0, j = 1; j\
    \ < n - 1; ++j) {\n            for (int k = n >> 1; (i ^= k) < k; k >>= 1);\n\
    \            if (j < i) std::swap(a[i], a[j]);\n        }\n        for (int s\
    \ = 1; s < n; s <<= 1) {\n            for (int i = 0; i < n; i += s * 2) {\n \
    \               for (int j = 0; j < s; ++j) {\n                    T tmp = a[i\
    \ + s + j] * w[s + j];\n                    a[i + s + j] = a[i + j] - tmp;\n \
    \                   a[i + j] += tmp;\n                }\n            }\n     \
    \   }\n        if (!inv) return;\n        T iv = T(n).inv(); \n        std::reverse(a.begin()\
    \ + 1, a.begin() + n);\n        for (int i = 0; i < n; ++i) a[i] *= iv;\n    }\n\
    \    static size_t maxsize() {\n        return max_size;\n    }\n    static std::vector<T>\
    \ convolution(std::vector<T> a, std::vector<T> b) {\n        if (a.empty() ||\
    \ b.empty()) return std::vector<T>();\n        int n = 1, sz = int(a.size()) +\
    \ int(b.size()) - 1;\n        while (n < sz) n <<= 1;\n        assert(n <= ntt_max_limit\
    \ && \"the result length exceeds the limit of the prime can support\");\n    \
    \    a.resize(n), b.resize(n);\n        ntt(a), ntt(b);\n        for (int i =\
    \ 0; i < n; ++i)\n            a[i] = a[i] * b[i];\n        ntt(a, true);\n   \
    \     a.resize(sz);\n        return a;\n    }\n};\n#line 2 \"Numeric/crt.hpp\"\
    \n\n// source: https://maspypy.github.io/library/mod/crt3.hpp\n\nconstexpr unsigned\
    \ int mod_pow_constexpr(unsigned long long a, unsigned long long n, unsigned int\
    \ mod) {\n    a %= mod;\n    unsigned long long res = 1;\n    for (int i = 0;\
    \ i < 32; ++i) {\n        if (n & 1) res = res * a % mod;\n        a = a * a %\
    \ mod, n /= 2;\n    }\n    return res;\n}\n\ntemplate <typename T, unsigned int\
    \ p0, unsigned int p1>\nT CRT2(unsigned long long a0, unsigned long long a1) {\n\
    \    static_assert(p0 < p1);\n    static constexpr unsigned long long x0_1 = mod_pow_constexpr(p0,\
    \ p1 - 2, p1);\n    unsigned long long c = (a1 - a0 + p1) * x0_1 % p1;\n    return\
    \ a0 + c * p0;\n}\n\ntemplate <typename T, unsigned int p0, unsigned int p1, unsigned\
    \ int p2>\nT CRT3(unsigned long long a0, unsigned long long a1, unsigned long\
    \ long a2) {\n    static_assert(p0 < p1 && p1 < p2);\n    static constexpr unsigned\
    \ long long x1 = mod_pow_constexpr(p0, p1 - 2, p1);\n    static constexpr unsigned\
    \ long long x2 = mod_pow_constexpr((unsigned long long)(p0) * p1 % p2, p2 - 2,\
    \ p2);\n    static constexpr unsigned long long p01 = (unsigned long long)(p0)\
    \ * p1;\n    unsigned long long c = (a1 - a0 + p1) * x1 % p1;\n    unsigned long\
    \ long ans_1 = a0 + c * p0;\n    c = (a2 - ans_1 % p2 + p2) * x2 % p2;\n    return\
    \ T(ans_1) + T(c) * T(p01);\n}\n#line 2 \"Numeric/barrett.hpp\"\n// Reference:\
    \ Atcoder Library https://github.com/atcoder/ac-library\n\n#ifdef _MSC_VER\n#include\
    \ <intrin.h>\n#endif\n\nstruct barrett {\n    unsigned int _m;\n    unsigned long\
    \ long im;\n    explicit barrett(unsigned int m) : _m(m), im((unsigned long long)(-1)\
    \ / m + 1) {}\n    unsigned int umod() const { return _m; }\n    unsigned int\
    \ modulo(unsigned long long z) const {\n        if (_m == 1) return 0;\n#ifdef\
    \ _MSC_VER\n        unsigned long long x;\n        _umul128(z, im, &x);\n#else\n\
    \        unsigned long long x = (unsigned long long)(((unsigned __int128)(z)*im)\
    \ >> 64);\n#endif\n        unsigned long long y = x * _m;\n        return (z -\
    \ y + (z < y ? _m : 0));\n    }\n    unsigned int mul(unsigned int a, unsigned\
    \ int b) const {\n        return modulo((unsigned long long)a * b);\n    }\n \
    \   unsigned long long floor(unsigned long long z) const {\n        if (_m ==\
    \ 1) return z;\n        unsigned long long x = (unsigned long long)(((unsigned\
    \ __int128)(z)*im) >> 64);\n        unsigned long long y = x * _m;\n        return\
    \ (z < y ? x - 1 : x);\n    }\n    std::pair<unsigned long long, unsigned int>\
    \ divmod(unsigned long long z) const {\n        if (_m == 1) return {z, 0};\n\
    \        unsigned long long x = (unsigned long long)(((unsigned __int128)(z)*im)\
    \ >> 64);\n        unsigned long long y = x * _m;\n        if (z < y) return {x\
    \ - 1, z - y + _m};\n        return {x, z - y};\n    }\n};\n#line 7 \"Misc/BigInteger.hpp\"\
    \n\n// Representation: https://maspypy.github.io/library/bigint/base.hpp\nstruct\
    \ BigInteger {\n    static constexpr long long TEN[] = {\n        1LL, 10LL, 100LL,\
    \ 1000LL, 10000LL, 100000LL, 1000000LL,\n        10000000LL, 100000000LL, 1000000000LL,\
    \ 10000000000LL,\n        100000000000LL, 1000000000000LL, 10000000000000LL,\n\
    \        100000000000000LL, 1000000000000000LL, 10000000000000000LL,\n       \
    \ 100000000000000000LL, 1000000000000000000LL,\n    };\n    static constexpr int\
    \ LOG = 9;\n    static constexpr int MOD = TEN[LOG];\n    using bint = BigInteger;\n\
    \    int sgn = 0;\n    std::vector<int> dat;\n\nprivate:\n    using digits = std::vector<int>;\n\
    \    static void trim(digits &a) {\n        while (!a.empty() && a.back() == 0)\
    \ a.pop_back();\n    }\n    static int compare_abs(const digits &a, const digits\
    \ &b) {\n        if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;\n\
    \        for (int i = int(a.size()) - 1; i >= 0; --i)\n            if (a[i] !=\
    \ b[i]) return a[i] < b[i] ? -1 : 1;\n        return 0;\n    }\n    static void\
    \ add_abs(digits &a, const digits &b) {\n        int m = int(b.size()), n = std::max(int(a.size()),\
    \ m), carry = 0;\n        a.resize(n + 1);\n        for (int i = 0; i < n; ++i)\
    \ {\n            int x = a[i] + (i < m ? b[i] : 0) + carry;\n            carry\
    \ = x >= MOD;\n            a[i] = x - carry * MOD;\n        }\n        a[n] =\
    \ carry;\n        if (!carry) a.pop_back();\n    }\n    // Requires a >= b. Both\
    \ add_abs and sub_abs permit a and b to alias.\n    static void sub_abs(digits\
    \ &a, const digits &b) {\n        int borrow = 0;\n        for (int i = 0; i <\
    \ int(a.size()); ++i) {\n            int x = a[i] - (i < int(b.size()) ? b[i]\
    \ : 0) - borrow;\n            borrow = x < 0;\n            a[i] = x + borrow *\
    \ MOD;\n        }\n        assert(!borrow);\n        trim(a);\n    }\n    static\
    \ void increment(digits &a) {\n        for (int &x : a) {\n            if (++x\
    \ < MOD) return;\n            x = 0;\n        }\n        a.push_back(1);\n   \
    \ }\n    static digits mul_digit(const digits &a, int b) {\n        if (a.empty()\
    \ || !b) return {};\n        if (b == 1) return a;\n        digits c(a.size()\
    \ + 1);\n        unsigned long long carry = 0;\n        for (int i = 0; i < int(a.size());\
    \ ++i) {\n            carry += 1ULL * a[i] * b;\n            c[i] = carry % MOD;\n\
    \            carry /= MOD;\n        }\n        c.back() = carry;\n        trim(c);\n\
    \        return c;\n    }\n    // Divides in place and returns the remainder;\
    \ 1 <= b < MOD.\n    static int div_digit(digits &a, int b) {\n        if (b ==\
    \ 1) return 0;\n        barrett divider(b);\n        unsigned long long rem =\
    \ 0;\n        for (int i = int(a.size()) - 1; i >= 0; --i) {\n            auto\
    \ [q, r] = divider.divmod(rem * MOD + a[i]);\n            a[i] = q;\n        \
    \    rem = r;\n        }\n        trim(a);\n        return rem;\n    }\n    static\
    \ digits mul_naive(const digits &a, const digits &b) {\n        std::vector<unsigned\
    \ long long> prod(a.size() + b.size());\n        constexpr unsigned long long\
    \ limit = 4ULL * MOD * MOD;\n        for (int i = 0; i < int(b.size()); ++i) {\n\
    \            for (int j = 0; j < int(a.size()); ++j) {\n                auto &x\
    \ = prod[i + j];\n                x += 1ULL * a[j] * b[i];\n                if\
    \ (x >= limit) x -= limit, prod[i + j + 1] += 4ULL * MOD;\n            }\n   \
    \     }\n        digits c(prod.size());\n        unsigned long long carry = 0;\n\
    \        for (int i = 0; i < int(prod.size()); ++i) {\n            carry += prod[i];\n\
    \            c[i] = carry % MOD;\n            carry /= MOD;\n        }\n     \
    \   assert(!carry);\n        trim(c);\n        return c;\n    }\n    template<int\
    \ P>\n    static auto mul_ntt(const digits &a, const digits &b) {\n        using\
    \ mint = static_modint<P>;\n        std::vector<mint> x(a.begin(), a.end());\n\
    \        if (&a != &b)\n            return NTT<mint>::convolution(std::move(x),\
    \ std::vector<mint>(b.begin(), b.end()));\n        int size = int(a.size() + b.size()\
    \ - 1);\n        x.resize(std::bit_ceil((unsigned int)size));\n        NTT<mint>::ntt(x);\n\
    \        for (auto &v : x) v *= v;\n        NTT<mint>::ntt(x, true);\n       \
    \ x.resize(size);\n        return x;\n    }\n    static digits mul_abs(const digits\
    \ &a, const digits &b) {\n        if (a.empty() || b.empty()) return {};\n   \
    \     if (b.size() == 1) return mul_digit(a, b[0]);\n        if (a.size() == 1)\
    \ return mul_digit(b, a[0]);\n        if (std::min(a.size(), b.size()) <= 128)\n\
    \            return a.size() < b.size() ? mul_naive(b, a) : mul_naive(a, b);\n\
    \        constexpr int p0 = 167772161, p1 = 469762049, p2 = 754974721;\n     \
    \   auto c0 = mul_ntt<p0>(a, b);\n        auto c1 = mul_ntt<p1>(a, b);\n     \
    \   auto c2 = mul_ntt<p2>(a, b);\n        digits c(c0.size());\n        c.reserve(a.size()\
    \ + b.size());\n        unsigned __int128 carry = 0;\n        for (int i = 0;\
    \ i < int(c.size()); ++i) {\n            carry += CRT3<unsigned __int128, p0,\
    \ p1, p2>(c0[i].val(), c1[i].val(), c2[i].val());\n            c[i] = carry %\
    \ MOD;\n            carry /= MOD;\n        }\n        while (carry) c.push_back(carry\
    \ % MOD), carry /= MOD;\n        trim(c);\n        return c;\n    }\n    static\
    \ std::pair<digits, digits> div_naive(const digits &a, const digits &b) {\n  \
    \      if (compare_abs(a, b) < 0) return {{}, a};\n        if (b.size() == 1)\
    \ {\n            digits q = a;\n            int r = div_digit(q, b[0]);\n    \
    \        return {std::move(q), r ? digits{r} : digits{}};\n        }\n       \
    \ int n = int(a.size()), m = int(b.size()), norm = MOD / (b.back() + 1);\n   \
    \     digits x = mul_digit(a, norm), y = mul_digit(b, norm), q(n - m + 1);\n \
    \       x.resize(n + 1);\n        barrett divider(y.back());\n        for (int\
    \ j = n - m; j >= 0; --j) {\n            unsigned long long top = 1ULL * x[j +\
    \ m] * MOD + x[j + m - 1];\n            unsigned long long estimate = std::min(divider.floor(top),\
    \ (unsigned long long)MOD - 1);\n            unsigned long long rem = top - estimate\
    \ * y.back();\n            while (rem < MOD && estimate * y[m - 2] > rem * MOD\
    \ + x[j + m - 2]) {\n                --estimate;\n                rem += y.back();\n\
    \            }\n            unsigned long long borrow = 0;\n            for (int\
    \ i = 0; i < m; ++i) {\n                unsigned long long product = estimate\
    \ * y[i] + borrow;\n                long long value = x[j + i] - (long long)(product\
    \ % MOD);\n                x[j + i] = value + (value < 0 ? MOD : 0);\n       \
    \         borrow = product / MOD + (value < 0);\n            }\n            long\
    \ long last = x[j + m] - (long long)borrow;\n            if (last < 0) {\n   \
    \             --estimate;\n                int carry = 0;\n                for\
    \ (int i = 0; i < m; ++i) {\n                    int value = x[j + i] + y[i] +\
    \ carry;\n                    carry = value >= MOD;\n                    x[j +\
    \ i] = value - carry * MOD;\n                }\n                last += carry;\n\
    \            }\n            assert(last == 0);\n            x[j + m] = last;\n\
    \            q[j] = estimate;\n        }\n        x.resize(m);\n        trim(x);\n\
    \        div_digit(x, norm);\n        trim(q);\n        return {std::move(q),\
    \ std::move(x)};\n    }\n    static void drop(digits &a, int k) {\n        a.erase(a.begin(),\
    \ a.begin() + std::min<size_t>(k, a.size()));\n    }\n    // b is normalized:\
    \ MOD/2 <= b.back(). Returns z with\n    // 0 <= MOD^(b.size()+precision)/b -\
    \ z < 2.\n    static digits reciprocal(const digits &b, int precision) {\n   \
    \     int k = std::min(32, precision), m = int(b.size());\n        digits power(m\
    \ + k + 1);\n        power.back() = 1;\n        digits z = div_naive(power, b).first;\n\
    \        while (k < precision) {\n            int next = std::min(precision, 2\
    \ * k - 1), d = std::min(m, 2 * k + 1);\n            digits top(b.end() - d, b.end());\n\
    \            digits square = mul_abs(z, z), correction = mul_abs(square, top);\n\
    \            bool rounded = std::any_of(correction.begin(), correction.begin()\
    \ + std::min<size_t>(d, correction.size()), [](int x) { return x != 0; });\n \
    \           drop(correction, d);\n            if (rounded) increment(correction);\n\
    \            increment(correction); // Keep the reciprocal below the exact value.\n\
    \            digits refined(k + z.size() + 1);\n            int carry = 0;\n \
    \           for (int i = 0; i < int(z.size()); ++i) {\n                int value\
    \ = z[i] * 2 + carry;\n                carry = value >= MOD;\n               \
    \ refined[k + i] = value - carry * MOD;\n            }\n            refined.back()\
    \ = carry;\n            trim(refined);\n            sub_abs(refined, correction);\n\
    \            // One guard limb bounds the next error by 1 + 6/MOD < 2.\n     \
    \       drop(refined, 2 * k - next);\n            z = std::move(refined);\n  \
    \          k = next;\n        }\n        return z;\n    }\n    static std::pair<digits,\
    \ digits> divmod_abs(const digits &a, const digits &b) {\n        assert(!b.empty());\n\
    \        if (compare_abs(a, b) < 0) return {{}, a};\n        if (b.size() <= 32\
    \ || a.size() - b.size() <= 32) return div_naive(a, b);\n        int norm = MOD\
    \ / (b.back() + 1);\n        digits x = mul_digit(a, norm), y = mul_digit(b, norm);\n\
    \        int precision = int(x.size() - y.size()) + 2;\n        digits inverse\
    \ = reciprocal(y, precision), q = mul_abs(x, inverse);\n        drop(q, int(y.size())\
    \ + precision);\n        digits product = mul_abs(y, q);\n        sub_abs(x, product);\n\
    \        if (compare_abs(x, y) >= 0) increment(q), sub_abs(x, y);\n        assert(compare_abs(x,\
    \ y) < 0);\n        div_digit(x, norm);\n        return {std::move(q), std::move(x)};\n\
    \    }\n    BigInteger(int sign, digits value) : sgn(value.empty() ? 0 : sign),\
    \ dat(std::move(value)) {}\n    bint &add_signed(const bint &p, int sign) {\n\
    \        if (!sign) return *this;\n        if (!sgn) {\n            dat = p.dat;\n\
    \            sgn = sign;\n        } else if (sgn == sign) add_abs(dat, p.dat);\n\
    \        else if (compare_abs(dat, p.dat) >= 0) {\n            sub_abs(dat, p.dat);\n\
    \            if (dat.empty()) sgn = 0;\n        } else {\n            digits result\
    \ = p.dat;\n            sub_abs(result, dat);\n            dat = std::move(result);\n\
    \            sgn = sign;\n        }\n        return *this;\n    }\n\npublic:\n\
    \    BigInteger() = default;\n    BigInteger(__int128 value) : sgn((value > 0)\
    \ - (value < 0)) {\n        unsigned __int128 magnitude = value;\n        if (value\
    \ < 0) magnitude = -magnitude;\n        while (magnitude) dat.push_back(magnitude\
    \ % MOD), magnitude /= MOD;\n    }\n    BigInteger(const std::string &s) {\n \
    \       assert(!s.empty());\n        int begin = s[0] == '-' || s[0] == '+';\n\
    \        assert(begin < int(s.size()));\n        sgn = s[0] == '-' ? -1 : 1;\n\
    \        dat.reserve((s.size() - begin + LOG - 1) / LOG);\n        for (int end\
    \ = int(s.size()); end > begin; end -= LOG) {\n            int value = 0;\n  \
    \          for (int i = std::max(begin, end - LOG); i < end; ++i) value = value\
    \ * 10 + s[i] - '0';\n            dat.push_back(value);\n        }\n        trim(dat);\n\
    \        if (dat.empty()) sgn = 0;\n    }\n    bool operator<(const bint &p) const\
    \ {\n        if (sgn != p.sgn) return sgn < p.sgn;\n        return sgn * compare_abs(dat,\
    \ p.dat) < 0;\n    }\n    bool operator>(const bint &p) const { return p < *this;\
    \ }\n    bool operator<=(const bint &p) const { return !(p < *this); }\n    bool\
    \ operator>=(const bint &p) const { return !(*this < p); }\n    bool operator==(const\
    \ bint &p) const { return sgn == p.sgn && dat == p.dat; }\n    bool operator!=(const\
    \ bint &p) const { return !(*this == p); }\n    bint &operator+=(const bint &p)\
    \ { return add_signed(p, p.sgn); }\n    bint &operator-=(const bint &p) { return\
    \ add_signed(p, -p.sgn); }\n    bint &operator*=(const bint &p) {\n        int\
    \ sign = sgn * p.sgn;\n        dat = mul_abs(dat, p.dat);\n        sgn = dat.empty()\
    \ ? 0 : sign;\n        return *this;\n    }\n    std::pair<bint, bint> divmod(const\
    \ bint &p) const {\n        auto [q, r] = divmod_abs(dat, p.dat);\n        return\
    \ {bint(sgn * p.sgn, std::move(q)), bint(sgn, std::move(r))};\n    }\n    friend\
    \ std::pair<bint, bint> divmod(const bint &a, const bint &b) { return a.divmod(b);\
    \ }\n    bint &operator/=(const bint &p) { return *this = divmod(p).first; }\n\
    \    bint &operator%=(const bint &p) { return *this = divmod(p).second; }\n  \
    \  bint operator-() const {\n        bint result = *this;\n        result.sgn\
    \ = -result.sgn;\n        return result;\n    }\n    bint operator+(const bint\
    \ &p) const { return bint(*this) += p; }\n    bint operator-(const bint &p) const\
    \ { return bint(*this) -= p; }\n    bint operator*(const bint &p) const { return\
    \ bint(sgn * p.sgn, mul_abs(dat, p.dat)); }\n    bint operator/(const bint &p)\
    \ const { return divmod(p).first; }\n    bint operator%(const bint &p) const {\
    \ return divmod(p).second; }\n    void swap(bint &p) {\n        std::swap(sgn,\
    \ p.sgn);\n        dat.swap(p.dat);\n    }\n    digits convolve(const digits &a,\
    \ const digits &b) { return mul_abs(a, b); }\n    std::string to_string() const\
    \ {\n        if (!sgn) return \"0\";\n        std::string s(dat.size() * LOG +\
    \ (sgn < 0), '\\0');\n        char *out = s.data();\n        if (sgn < 0) *out++\
    \ = '-';\n        out = std::to_chars(out, out + LOG, dat.back()).ptr;\n     \
    \   for (int i = int(dat.size()) - 2; i >= 0; --i) {\n            char buffer[LOG];\n\
    \            int size = std::to_chars(buffer, buffer + LOG, dat[i]).ptr - buffer;\n\
    \            std::fill_n(out, LOG - size, '0');\n            std::copy_n(buffer,\
    \ size, out + LOG - size);\n            out += LOG;\n        }\n        s.resize(out\
    \ - s.data());\n        return s;\n    }\n    friend std::istream &operator>>(std::istream\
    \ &is, bint &p) {\n        std::string s;\n        if (is >> s) p = bint(s);\n\
    \        return is;\n    }\n    friend std::ostream &operator<<(std::ostream &os,\
    \ const bint &p) { return os << p.to_string(); }\n    // Low 64 bits, ignoring\
    \ overflow.\n    long long to_ll() const {\n        unsigned long long x = 0;\n\
    \        for (int i = int(dat.size()) - 1; i >= 0; --i) x = MOD * x + dat[i];\n\
    \        return static_cast<long long>(sgn < 0 ? -x : x);\n    }\n};\n"
  code: "#pragma once\n\n#include \"Numeric/Modint.hpp\"\n#include \"Polynomial/NTT.hpp\"\
    \n#include \"Numeric/crt.hpp\"\n#include \"Numeric/barrett.hpp\"\n\n// Representation:\
    \ https://maspypy.github.io/library/bigint/base.hpp\nstruct BigInteger {\n   \
    \ static constexpr long long TEN[] = {\n        1LL, 10LL, 100LL, 1000LL, 10000LL,\
    \ 100000LL, 1000000LL,\n        10000000LL, 100000000LL, 1000000000LL, 10000000000LL,\n\
    \        100000000000LL, 1000000000000LL, 10000000000000LL,\n        100000000000000LL,\
    \ 1000000000000000LL, 10000000000000000LL,\n        100000000000000000LL, 1000000000000000000LL,\n\
    \    };\n    static constexpr int LOG = 9;\n    static constexpr int MOD = TEN[LOG];\n\
    \    using bint = BigInteger;\n    int sgn = 0;\n    std::vector<int> dat;\n\n\
    private:\n    using digits = std::vector<int>;\n    static void trim(digits &a)\
    \ {\n        while (!a.empty() && a.back() == 0) a.pop_back();\n    }\n    static\
    \ int compare_abs(const digits &a, const digits &b) {\n        if (a.size() !=\
    \ b.size()) return a.size() < b.size() ? -1 : 1;\n        for (int i = int(a.size())\
    \ - 1; i >= 0; --i)\n            if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;\n\
    \        return 0;\n    }\n    static void add_abs(digits &a, const digits &b)\
    \ {\n        int m = int(b.size()), n = std::max(int(a.size()), m), carry = 0;\n\
    \        a.resize(n + 1);\n        for (int i = 0; i < n; ++i) {\n           \
    \ int x = a[i] + (i < m ? b[i] : 0) + carry;\n            carry = x >= MOD;\n\
    \            a[i] = x - carry * MOD;\n        }\n        a[n] = carry;\n     \
    \   if (!carry) a.pop_back();\n    }\n    // Requires a >= b. Both add_abs and\
    \ sub_abs permit a and b to alias.\n    static void sub_abs(digits &a, const digits\
    \ &b) {\n        int borrow = 0;\n        for (int i = 0; i < int(a.size()); ++i)\
    \ {\n            int x = a[i] - (i < int(b.size()) ? b[i] : 0) - borrow;\n   \
    \         borrow = x < 0;\n            a[i] = x + borrow * MOD;\n        }\n \
    \       assert(!borrow);\n        trim(a);\n    }\n    static void increment(digits\
    \ &a) {\n        for (int &x : a) {\n            if (++x < MOD) return;\n    \
    \        x = 0;\n        }\n        a.push_back(1);\n    }\n    static digits\
    \ mul_digit(const digits &a, int b) {\n        if (a.empty() || !b) return {};\n\
    \        if (b == 1) return a;\n        digits c(a.size() + 1);\n        unsigned\
    \ long long carry = 0;\n        for (int i = 0; i < int(a.size()); ++i) {\n  \
    \          carry += 1ULL * a[i] * b;\n            c[i] = carry % MOD;\n      \
    \      carry /= MOD;\n        }\n        c.back() = carry;\n        trim(c);\n\
    \        return c;\n    }\n    // Divides in place and returns the remainder;\
    \ 1 <= b < MOD.\n    static int div_digit(digits &a, int b) {\n        if (b ==\
    \ 1) return 0;\n        barrett divider(b);\n        unsigned long long rem =\
    \ 0;\n        for (int i = int(a.size()) - 1; i >= 0; --i) {\n            auto\
    \ [q, r] = divider.divmod(rem * MOD + a[i]);\n            a[i] = q;\n        \
    \    rem = r;\n        }\n        trim(a);\n        return rem;\n    }\n    static\
    \ digits mul_naive(const digits &a, const digits &b) {\n        std::vector<unsigned\
    \ long long> prod(a.size() + b.size());\n        constexpr unsigned long long\
    \ limit = 4ULL * MOD * MOD;\n        for (int i = 0; i < int(b.size()); ++i) {\n\
    \            for (int j = 0; j < int(a.size()); ++j) {\n                auto &x\
    \ = prod[i + j];\n                x += 1ULL * a[j] * b[i];\n                if\
    \ (x >= limit) x -= limit, prod[i + j + 1] += 4ULL * MOD;\n            }\n   \
    \     }\n        digits c(prod.size());\n        unsigned long long carry = 0;\n\
    \        for (int i = 0; i < int(prod.size()); ++i) {\n            carry += prod[i];\n\
    \            c[i] = carry % MOD;\n            carry /= MOD;\n        }\n     \
    \   assert(!carry);\n        trim(c);\n        return c;\n    }\n    template<int\
    \ P>\n    static auto mul_ntt(const digits &a, const digits &b) {\n        using\
    \ mint = static_modint<P>;\n        std::vector<mint> x(a.begin(), a.end());\n\
    \        if (&a != &b)\n            return NTT<mint>::convolution(std::move(x),\
    \ std::vector<mint>(b.begin(), b.end()));\n        int size = int(a.size() + b.size()\
    \ - 1);\n        x.resize(std::bit_ceil((unsigned int)size));\n        NTT<mint>::ntt(x);\n\
    \        for (auto &v : x) v *= v;\n        NTT<mint>::ntt(x, true);\n       \
    \ x.resize(size);\n        return x;\n    }\n    static digits mul_abs(const digits\
    \ &a, const digits &b) {\n        if (a.empty() || b.empty()) return {};\n   \
    \     if (b.size() == 1) return mul_digit(a, b[0]);\n        if (a.size() == 1)\
    \ return mul_digit(b, a[0]);\n        if (std::min(a.size(), b.size()) <= 128)\n\
    \            return a.size() < b.size() ? mul_naive(b, a) : mul_naive(a, b);\n\
    \        constexpr int p0 = 167772161, p1 = 469762049, p2 = 754974721;\n     \
    \   auto c0 = mul_ntt<p0>(a, b);\n        auto c1 = mul_ntt<p1>(a, b);\n     \
    \   auto c2 = mul_ntt<p2>(a, b);\n        digits c(c0.size());\n        c.reserve(a.size()\
    \ + b.size());\n        unsigned __int128 carry = 0;\n        for (int i = 0;\
    \ i < int(c.size()); ++i) {\n            carry += CRT3<unsigned __int128, p0,\
    \ p1, p2>(c0[i].val(), c1[i].val(), c2[i].val());\n            c[i] = carry %\
    \ MOD;\n            carry /= MOD;\n        }\n        while (carry) c.push_back(carry\
    \ % MOD), carry /= MOD;\n        trim(c);\n        return c;\n    }\n    static\
    \ std::pair<digits, digits> div_naive(const digits &a, const digits &b) {\n  \
    \      if (compare_abs(a, b) < 0) return {{}, a};\n        if (b.size() == 1)\
    \ {\n            digits q = a;\n            int r = div_digit(q, b[0]);\n    \
    \        return {std::move(q), r ? digits{r} : digits{}};\n        }\n       \
    \ int n = int(a.size()), m = int(b.size()), norm = MOD / (b.back() + 1);\n   \
    \     digits x = mul_digit(a, norm), y = mul_digit(b, norm), q(n - m + 1);\n \
    \       x.resize(n + 1);\n        barrett divider(y.back());\n        for (int\
    \ j = n - m; j >= 0; --j) {\n            unsigned long long top = 1ULL * x[j +\
    \ m] * MOD + x[j + m - 1];\n            unsigned long long estimate = std::min(divider.floor(top),\
    \ (unsigned long long)MOD - 1);\n            unsigned long long rem = top - estimate\
    \ * y.back();\n            while (rem < MOD && estimate * y[m - 2] > rem * MOD\
    \ + x[j + m - 2]) {\n                --estimate;\n                rem += y.back();\n\
    \            }\n            unsigned long long borrow = 0;\n            for (int\
    \ i = 0; i < m; ++i) {\n                unsigned long long product = estimate\
    \ * y[i] + borrow;\n                long long value = x[j + i] - (long long)(product\
    \ % MOD);\n                x[j + i] = value + (value < 0 ? MOD : 0);\n       \
    \         borrow = product / MOD + (value < 0);\n            }\n            long\
    \ long last = x[j + m] - (long long)borrow;\n            if (last < 0) {\n   \
    \             --estimate;\n                int carry = 0;\n                for\
    \ (int i = 0; i < m; ++i) {\n                    int value = x[j + i] + y[i] +\
    \ carry;\n                    carry = value >= MOD;\n                    x[j +\
    \ i] = value - carry * MOD;\n                }\n                last += carry;\n\
    \            }\n            assert(last == 0);\n            x[j + m] = last;\n\
    \            q[j] = estimate;\n        }\n        x.resize(m);\n        trim(x);\n\
    \        div_digit(x, norm);\n        trim(q);\n        return {std::move(q),\
    \ std::move(x)};\n    }\n    static void drop(digits &a, int k) {\n        a.erase(a.begin(),\
    \ a.begin() + std::min<size_t>(k, a.size()));\n    }\n    // b is normalized:\
    \ MOD/2 <= b.back(). Returns z with\n    // 0 <= MOD^(b.size()+precision)/b -\
    \ z < 2.\n    static digits reciprocal(const digits &b, int precision) {\n   \
    \     int k = std::min(32, precision), m = int(b.size());\n        digits power(m\
    \ + k + 1);\n        power.back() = 1;\n        digits z = div_naive(power, b).first;\n\
    \        while (k < precision) {\n            int next = std::min(precision, 2\
    \ * k - 1), d = std::min(m, 2 * k + 1);\n            digits top(b.end() - d, b.end());\n\
    \            digits square = mul_abs(z, z), correction = mul_abs(square, top);\n\
    \            bool rounded = std::any_of(correction.begin(), correction.begin()\
    \ + std::min<size_t>(d, correction.size()), [](int x) { return x != 0; });\n \
    \           drop(correction, d);\n            if (rounded) increment(correction);\n\
    \            increment(correction); // Keep the reciprocal below the exact value.\n\
    \            digits refined(k + z.size() + 1);\n            int carry = 0;\n \
    \           for (int i = 0; i < int(z.size()); ++i) {\n                int value\
    \ = z[i] * 2 + carry;\n                carry = value >= MOD;\n               \
    \ refined[k + i] = value - carry * MOD;\n            }\n            refined.back()\
    \ = carry;\n            trim(refined);\n            sub_abs(refined, correction);\n\
    \            // One guard limb bounds the next error by 1 + 6/MOD < 2.\n     \
    \       drop(refined, 2 * k - next);\n            z = std::move(refined);\n  \
    \          k = next;\n        }\n        return z;\n    }\n    static std::pair<digits,\
    \ digits> divmod_abs(const digits &a, const digits &b) {\n        assert(!b.empty());\n\
    \        if (compare_abs(a, b) < 0) return {{}, a};\n        if (b.size() <= 32\
    \ || a.size() - b.size() <= 32) return div_naive(a, b);\n        int norm = MOD\
    \ / (b.back() + 1);\n        digits x = mul_digit(a, norm), y = mul_digit(b, norm);\n\
    \        int precision = int(x.size() - y.size()) + 2;\n        digits inverse\
    \ = reciprocal(y, precision), q = mul_abs(x, inverse);\n        drop(q, int(y.size())\
    \ + precision);\n        digits product = mul_abs(y, q);\n        sub_abs(x, product);\n\
    \        if (compare_abs(x, y) >= 0) increment(q), sub_abs(x, y);\n        assert(compare_abs(x,\
    \ y) < 0);\n        div_digit(x, norm);\n        return {std::move(q), std::move(x)};\n\
    \    }\n    BigInteger(int sign, digits value) : sgn(value.empty() ? 0 : sign),\
    \ dat(std::move(value)) {}\n    bint &add_signed(const bint &p, int sign) {\n\
    \        if (!sign) return *this;\n        if (!sgn) {\n            dat = p.dat;\n\
    \            sgn = sign;\n        } else if (sgn == sign) add_abs(dat, p.dat);\n\
    \        else if (compare_abs(dat, p.dat) >= 0) {\n            sub_abs(dat, p.dat);\n\
    \            if (dat.empty()) sgn = 0;\n        } else {\n            digits result\
    \ = p.dat;\n            sub_abs(result, dat);\n            dat = std::move(result);\n\
    \            sgn = sign;\n        }\n        return *this;\n    }\n\npublic:\n\
    \    BigInteger() = default;\n    BigInteger(__int128 value) : sgn((value > 0)\
    \ - (value < 0)) {\n        unsigned __int128 magnitude = value;\n        if (value\
    \ < 0) magnitude = -magnitude;\n        while (magnitude) dat.push_back(magnitude\
    \ % MOD), magnitude /= MOD;\n    }\n    BigInteger(const std::string &s) {\n \
    \       assert(!s.empty());\n        int begin = s[0] == '-' || s[0] == '+';\n\
    \        assert(begin < int(s.size()));\n        sgn = s[0] == '-' ? -1 : 1;\n\
    \        dat.reserve((s.size() - begin + LOG - 1) / LOG);\n        for (int end\
    \ = int(s.size()); end > begin; end -= LOG) {\n            int value = 0;\n  \
    \          for (int i = std::max(begin, end - LOG); i < end; ++i) value = value\
    \ * 10 + s[i] - '0';\n            dat.push_back(value);\n        }\n        trim(dat);\n\
    \        if (dat.empty()) sgn = 0;\n    }\n    bool operator<(const bint &p) const\
    \ {\n        if (sgn != p.sgn) return sgn < p.sgn;\n        return sgn * compare_abs(dat,\
    \ p.dat) < 0;\n    }\n    bool operator>(const bint &p) const { return p < *this;\
    \ }\n    bool operator<=(const bint &p) const { return !(p < *this); }\n    bool\
    \ operator>=(const bint &p) const { return !(*this < p); }\n    bool operator==(const\
    \ bint &p) const { return sgn == p.sgn && dat == p.dat; }\n    bool operator!=(const\
    \ bint &p) const { return !(*this == p); }\n    bint &operator+=(const bint &p)\
    \ { return add_signed(p, p.sgn); }\n    bint &operator-=(const bint &p) { return\
    \ add_signed(p, -p.sgn); }\n    bint &operator*=(const bint &p) {\n        int\
    \ sign = sgn * p.sgn;\n        dat = mul_abs(dat, p.dat);\n        sgn = dat.empty()\
    \ ? 0 : sign;\n        return *this;\n    }\n    std::pair<bint, bint> divmod(const\
    \ bint &p) const {\n        auto [q, r] = divmod_abs(dat, p.dat);\n        return\
    \ {bint(sgn * p.sgn, std::move(q)), bint(sgn, std::move(r))};\n    }\n    friend\
    \ std::pair<bint, bint> divmod(const bint &a, const bint &b) { return a.divmod(b);\
    \ }\n    bint &operator/=(const bint &p) { return *this = divmod(p).first; }\n\
    \    bint &operator%=(const bint &p) { return *this = divmod(p).second; }\n  \
    \  bint operator-() const {\n        bint result = *this;\n        result.sgn\
    \ = -result.sgn;\n        return result;\n    }\n    bint operator+(const bint\
    \ &p) const { return bint(*this) += p; }\n    bint operator-(const bint &p) const\
    \ { return bint(*this) -= p; }\n    bint operator*(const bint &p) const { return\
    \ bint(sgn * p.sgn, mul_abs(dat, p.dat)); }\n    bint operator/(const bint &p)\
    \ const { return divmod(p).first; }\n    bint operator%(const bint &p) const {\
    \ return divmod(p).second; }\n    void swap(bint &p) {\n        std::swap(sgn,\
    \ p.sgn);\n        dat.swap(p.dat);\n    }\n    digits convolve(const digits &a,\
    \ const digits &b) { return mul_abs(a, b); }\n    std::string to_string() const\
    \ {\n        if (!sgn) return \"0\";\n        std::string s(dat.size() * LOG +\
    \ (sgn < 0), '\\0');\n        char *out = s.data();\n        if (sgn < 0) *out++\
    \ = '-';\n        out = std::to_chars(out, out + LOG, dat.back()).ptr;\n     \
    \   for (int i = int(dat.size()) - 2; i >= 0; --i) {\n            char buffer[LOG];\n\
    \            int size = std::to_chars(buffer, buffer + LOG, dat[i]).ptr - buffer;\n\
    \            std::fill_n(out, LOG - size, '0');\n            std::copy_n(buffer,\
    \ size, out + LOG - size);\n            out += LOG;\n        }\n        s.resize(out\
    \ - s.data());\n        return s;\n    }\n    friend std::istream &operator>>(std::istream\
    \ &is, bint &p) {\n        std::string s;\n        if (is >> s) p = bint(s);\n\
    \        return is;\n    }\n    friend std::ostream &operator<<(std::ostream &os,\
    \ const bint &p) { return os << p.to_string(); }\n    // Low 64 bits, ignoring\
    \ overflow.\n    long long to_ll() const {\n        unsigned long long x = 0;\n\
    \        for (int i = int(dat.size()) - 1; i >= 0; --i) x = MOD * x + dat[i];\n\
    \        return static_cast<long long>(sgn < 0 ? -x : x);\n    }\n};\n"
  dependsOn:
  - Numeric/Modint.hpp
  - Numeric/internal_math.hpp
  - Polynomial/NTT.hpp
  - Numeric/internal_primitive_root.hpp
  - Numeric/crt.hpp
  - Numeric/barrett.hpp
  isVerificationFile: false
  path: Misc/BigInteger.hpp
  requiredBy: []
  timestamp: '2026-12-01 21:47:18+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/1_library_checker/biginteger/multiplication_of_big_integers.test.cpp
  - test/1_library_checker/biginteger/division_of_big_integers.test.cpp
  - test/1_library_checker/biginteger/addition_of_big_integers.test.cpp
documentation_of: Misc/BigInteger.hpp
layout: document
title: BigInteger
---

Signed arbitrary-precision integers with base $10^9$ limbs. Uses the existing NTT and CRT templates for large products, and a precision-doubling integer Newton reciprocal for large division.

## Representation

```cpp
using bint = BigInteger;
static constexpr int LOG = 9;
static constexpr int MOD = 1000000000;
int sgn;
std::vector<int> dat;
```

`sgn` is -1, 0, or 1. `dat` stores the absolute value in little-endian order. Zero has `sgn == 0` and an empty vector; a nonzero value has no leading zero limbs. These fields remain public for compatibility; preserve these invariants when accessing them directly.

## Constructors

```cpp
BigInteger();
BigInteger(__int128 value);
BigInteger(const std::string &value);
```

The default constructor creates zero. The integer constructor supports the entire signed `__int128` range. Decimal strings may start with `-` or `+`; leading zeroes are accepted and normalized. Strings must contain at least one digit and otherwise consist of decimal digits.

## Comparisons

```cpp
bool operator<(const BigInteger &p) const;
bool operator>(const BigInteger &p) const;
bool operator<=(const BigInteger &p) const;
bool operator>=(const BigInteger &p) const;
bool operator==(const BigInteger &p) const;
bool operator!=(const BigInteger &p) const;
```

Compare signed values. Worst-case time is linear in the number of limbs.

## Unary minus

```cpp
BigInteger operator-() const;
```

Returns a copy with its sign reversed. Zero remains zero. Time is linear in the number of limbs because the digit vector is copied.

## Addition and subtraction

```cpp
BigInteger operator+(const BigInteger &p) const;
BigInteger operator-(const BigInteger &p) const;
BigInteger &operator+=(const BigInteger &p);
BigInteger &operator-=(const BigInteger &p);
```

Compute signed sums and differences in linear time. Compound assignments modify the left operand and return a reference to it. Self-aliasing operations such as `a += a` and `a -= a` are supported.

## Multiplication

```cpp
BigInteger operator*(const BigInteger &p) const;
BigInteger &operator*=(const BigInteger &p);
```

Compute the signed product. Multiplication dispatches between a scalar product, a small-side schoolbook product, and exact three-prime NTT/CRT. Squaring uses one forward NTT per prime instead of two. Self-aliasing `a *= a` is supported.

Large products must fit the existing NTT primes' transform-length limit (the smallest is $2^{24}$). This covers the Library Checker division limits. The exact CRT coefficient bound also holds for normalized base-$10^9$ digits within that transform limit.

## Quotient and remainder

```cpp
std::pair<BigInteger, BigInteger> divmod(const BigInteger &b) const;
std::pair<BigInteger, BigInteger> divmod(const BigInteger &a, const BigInteger &b);
```

Both forms return `{quotient, remainder}`. The first divides the current value by `b`; the second divides `a` by `b`. Use either form when both results are needed, to avoid computing the division twice.

Division truncates toward zero, matching C++ integer division. The remainder is zero or has the dividend's sign:

| Dividend | Divisor | Quotient | Remainder |
|---:|---:|---:|---:|
| 17 | 5 | 3 | 2 |
| -17 | 5 | -3 | -2 |
| 17 | -5 | -3 | 2 |
| -17 | -5 | 3 | -2 |

For any nonzero divisor, $a = qb + r$ and $|r| < |b|$. Division by zero violates a precondition and is guarded by an assertion.

With $n$ dividend limbs, $m$ divisor limbs, and $k=n-m+1$ quotient limbs:

- A single-limb divisor uses a linear pass with the existing Barrett divider.
- Small divisors or short quotients use normalized schoolbook division in $O(mk)$.
- Large division uses an integer reciprocal with growing precision, followed by a product and at most one quotient correction. Its cost is $O(M(n))$ under the usual multiplication scaling assumption, where $M(n)$ denotes multiplication cost. The reciprocal's initial schoolbook calculation also costs a linear pass times a fixed base precision.

The normalized reciprocal is kept below its exact value with absolute error less than 2 at its current scale. Each refinement doubles precision minus one guard limb. The guard limb prevents rounding errors from growing between refinements; the final reciprocal scale is $B^{s+2}$, where $B=10^9$ and $s$ is the normalized dividend's limb count.

## Division and remainder operators

```cpp
BigInteger operator/(const BigInteger &p) const;
BigInteger operator%(const BigInteger &p) const;
BigInteger &operator/=(const BigInteger &p);
BigInteger &operator%=(const BigInteger &p);
```

Return or assign the quotient or remainder from `divmod`. The divisor must be nonzero. Compound assignments return a reference to the left operand and support self-aliasing: for nonzero `a`, `a /= a` produces 1 and `a %= a` produces 0.

## Decimal string conversion

```cpp
std::string to_string() const;
```

Returns canonical decimal notation, without leading zeroes or a leading `+`. Zero is written as `"0"`. Time is linear in the output length.

## Stream input and output

```cpp
std::istream &operator>>(std::istream &is, BigInteger &p);
std::ostream &operator<<(std::ostream &os, const BigInteger &p);
```

Extraction reads one decimal token using the string constructor. If reading the token fails, the previous value is unchanged. Insertion writes canonical decimal notation. Both return the stream reference.

## Conversion to long long

```cpp
long long to_ll() const;
```

Returns the low 64 bits as a signed `long long`, ignoring overflow. This is not a checked conversion. Time is linear in the number of limbs.

## Swap

```cpp
void swap(BigInteger &p);
```

Exchanges signs and digit vectors in constant time.

## Digit-vector multiplication

```cpp
std::vector<int> convolve(const std::vector<int> &a, const std::vector<int> &b);
```

Multiplies nonnegative, normalized base-$10^9$ digit vectors. Returns the carried product, not raw convolution coefficients. This method remains public for compatibility and uses the same multiplication paths and limits as `operator*`.
