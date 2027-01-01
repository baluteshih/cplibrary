---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: DataStructure/Convex/SlopeTrick.hpp
    title: Slope Trick
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/3_yukicoder/2114.test.cpp
    title: test/3_yukicoder/2114.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - "https://maspypy.com/slope-trick-3-slope-trick-\u306E\u51F8\u5171\u5F79"
  bundledCode: "#line 2 \"DataStructure/Convex/ConjugateSlopeTrick.hpp\"\n\n#line\
    \ 2 \"DataStructure/Convex/SlopeTrick.hpp\"\n\n/*\nreference: https://maspypy.com/slope-trick-1-\u89E3\
    \u8AAC\u7DE8\n*/\n\ntemplate<typename T, T INF = std::numeric_limits<T>::max()\
    \ / 2>\nclass SlopeTrick {\n    using min_heap = std::priority_queue<T, std::vector<T>,\
    \ std::greater<T>>;\n    using max_heap = std::priority_queue<T>;\n    max_heap\
    \ pq_l;\n    min_heap pq_r;\n    // h(x) = c + s*x + left and right hinges. Positive\
    \ s implies L is empty,\n    // negative s implies R is empty. Only finite breakpoints\
    \ enter the heaps.\n    T c{};\nprotected:\n    long long s = 0;\n    bool negative_infinity\
    \ = false;\n    T top_l() const { return pq_l.empty() ? -INF : pq_l.top() + add_l;\
    \ }\n    T top_r() const { return pq_r.empty() ? INF : pq_r.top() + add_r; }\n\
    \    T pop_l() { assert(!pq_l.empty()); T res = top_l(); pq_l.pop(); return res;\
    \ }\n    T pop_r() { assert(!pq_r.empty()); T res = top_r(); pq_r.pop(); return\
    \ res; }\n    void push_l(T a) { if (pq_l.empty()) add_l = 0; pq_l.push(a - add_l);\
    \ }\n    void push_r(T a) { if (pq_r.empty()) add_r = 0; pq_r.push(a - add_r);\
    \ }\n    T add_l{}, add_r{};\n\n    // Normalize the residual slope, moving only\
    \ actual breakpoints.\n    void add_slope(__int128 delta) {\n        if (negative_infinity)\
    \ return;\n        delta += s;\n        while (delta > 0 && !pq_l.empty()) {\n\
    \            T x = pop_l();\n            c += x;\n            push_r(x);\n   \
    \         --delta;\n        }\n        while (delta < 0 && !pq_r.empty()) {\n\
    \            T x = pop_r();\n            c -= x;\n            push_l(x);\n   \
    \         ++delta;\n        }\n        assert(LLONG_MIN <= delta && delta <= LLONG_MAX);\n\
    \        s = static_cast<long long>(delta);\n    }\npublic:\n    SlopeTrick()\
    \ = default;\n    bool is_inf(T v) { return v >= INF || v <= -INF; }\n    int\
    \ size_l() { return pq_l.size(); }\n    int size_r() { return pq_r.size(); }\n\
    \    int size() { return size_l() + size_r(); }\n    T top() { return s || negative_infinity\
    \ ? -INF : c; }\n    std::pair<T, T> top_interval() {\n        if (s || negative_infinity)\
    \ return {INF, -INF};\n        return {top_l(), top_r()};\n    }\n    SlopeTrick&\
    \ add_const(T a) { if (!negative_infinity) c += a; return *this; }\n    SlopeTrick&\
    \ add_x_minus_a(T a) {\n        if (negative_infinity) return *this;\n       \
    \ if (s < 0) {\n            ++s;\n            c -= a;\n            push_l(a);\n\
    \            return *this;\n        }\n        if (!pq_l.empty() && top_l() >\
    \ a) c += top_l() - a;\n        push_l(a), push_r(pop_l());\n        return *this;\n\
    \    }\n    SlopeTrick& add_a_minus_x(T a) {\n        if (negative_infinity) return\
    \ *this;\n        if (s > 0) {\n            --s;\n            c += a;\n      \
    \      push_r(a);\n            return *this;\n        }\n        if (!pq_r.empty()\
    \ && top_r() < a) c += a - top_r();\n        push_r(a), push_l(pop_r());\n   \
    \     return *this;\n    }\n    SlopeTrick& add_abs(T a) { return add_x_minus_a(a).add_a_minus_x(a);\
    \ } \n    SlopeTrick& add_linear(int a, T b) {\n        add_const(b);\n      \
    \  add_slope(a);\n        return *this;\n    }\n    SlopeTrick& shift(T a) {\n\
    \        if (negative_infinity) return *this;\n        c -= s * a;\n        if\
    \ (!pq_l.empty()) add_l += a;\n        if (!pq_r.empty()) add_r += a;\n      \
    \  return *this;\n    }\n    SlopeTrick& sliding_window_minimum(T a, T b) {\n\
    \        assert(a <= b);\n        if (negative_infinity) return *this;\n     \
    \   if (s > 0) return shift(b);\n        if (s < 0) return shift(a);\n       \
    \ if (!pq_l.empty()) add_l += a;\n        if (!pq_r.empty()) add_r += b;\n   \
    \     return *this;\n    }\n    SlopeTrick& prefix_min() {\n        if (s > 0)\
    \ negative_infinity = true;\n        min_heap().swap(pq_r);\n        return *this;\n\
    \    }\n    SlopeTrick& suffix_min() {\n        if (s < 0) negative_infinity =\
    \ true;\n        max_heap().swap(pq_l);\n        return *this;\n    }\n    T eval(T\
    \ x) {\n        if (negative_infinity) return -INF;\n        T res = c + s * x;\n\
    \        auto tl = pq_l; auto tr = pq_r;\n        for (; !tl.empty(); tl.pop())\
    \ res += std::max(T(0), (tl.top() + add_l) - x);\n        for (; !tr.empty();\
    \ tr.pop()) res += std::max(T(0), x - (tr.top() + add_r));\n        return res;\n\
    \    }\n};\n#line 4 \"DataStructure/Convex/ConjugateSlopeTrick.hpp\"\n\n/*\nreference:\
    \ https://maspypy.com/slope-trick-3-slope-trick-\u306E\u51F8\u5171\u5F79 \n*/\n\
    \ntemplate<typename T, T INF = std::numeric_limits<T>::max() / 2>\nclass ConjugateSlopeTrick\
    \ : private SlopeTrick<T, INF> {\n    using super = SlopeTrick<T, INF>;\n    //\
    \ Primal translations and window endpoints are integral.\n    static __int128\
    \ coordinate(T x) {\n        if constexpr (std::is_floating_point_v<T>) {\n  \
    \          assert(std::trunc(x) == x && -0x1p63L <= x && x < 0x1p63L);\n     \
    \   }\n        return static_cast<__int128>(x);\n    }\npublic:\n    ConjugateSlopeTrick()\
    \ : super() {}\n    using super::is_inf;\n    T f0() { return -super::top(); }\n\
    \    ConjugateSlopeTrick& add_const(T a) {\n        if (!super::negative_infinity)\
    \ super::add_const(-a);\n        return *this;\n    }\n    ConjugateSlopeTrick&\
    \ add_x_minus_a(T c, T a = 0) {\n        if (super::negative_infinity || c ==\
    \ 0) return *this;\n        auto center = coordinate(a);\n        super::add_slope(-center);\n\
    \        super::sliding_window_minimum(std::min(T(0), c), std::max(T(0), c));\n\
    \        super::add_slope(center);\n        return *this;\n    }\n    ConjugateSlopeTrick&\
    \ add_abs(T c, T a = 0) {\n        if (super::negative_infinity) return *this;\n\
    \        return add_x_minus_a(c, a).add_x_minus_a(-c, a);\n    }\n    ConjugateSlopeTrick&\
    \ add_linear(T a, T b = 0) {\n        if (!super::negative_infinity) super::shift(a).add_const(-b);\n\
    \        return *this;\n    }\n    ConjugateSlopeTrick& shift(int a) { return\
    \ super::add_slope(-static_cast<long long>(a)), *this; }\n    ConjugateSlopeTrick&\
    \ sliding_window_minimum(T a, T b) {\n        assert(a <= b);\n        if (super::negative_infinity)\
    \ return *this;\n        auto l = coordinate(a), r = coordinate(b);\n        super::add_slope(l);\n\
    \        for (auto i = l; i < r; ++i) super::add_x_minus_a(0);\n        return\
    \ *this;\n    }\n    ConjugateSlopeTrick& convolve(const std::vector<T>& g, int\
    \ base = 0) {\n        assert(!g.empty());\n        if (super::negative_infinity)\
    \ return *this;\n        add_const(g[0]);\n        for (int i = 1; i < int(g.size());\
    \ ++i) super::add_a_minus_x(g[i - 1] - g[i]);\n        if (base != 0) shift(base);\n\
    \        return *this;\n    }\n    ConjugateSlopeTrick& clear_left() { return\
    \ super::suffix_min(), *this; }\n    ConjugateSlopeTrick& clear_right() { return\
    \ super::prefix_min(), *this; }\n    T min_val(T p = 0) {\n        return -super::eval(p);\n\
    \    }\n    T eval(T x = 0) {\n        if (x == 0) return f0();\n        if (super::negative_infinity)\
    \ return INF;\n        auto left = static_cast<__int128>(super::s) - super::size_l();\n\
    \        auto right = static_cast<__int128>(super::s) + super::size_r();\n   \
    \     if (!(left <= x && x <= right)) return INF;\n        __int128 i;\n     \
    \   if constexpr (std::is_floating_point_v<T>) i = static_cast<__int128>(std::floor(x));\n\
    \        else i = static_cast<__int128>(x);\n        // Check again in integer\
    \ arithmetic at rounded floating-point endpoints.\n        if (i < left || i >\
    \ right) return INF;\n        super::add_slope(-i);\n        T res = f0();\n \
    \       if constexpr (std::is_floating_point_v<T>) {\n            T frac = x -\
    \ static_cast<T>(i);\n            if (frac) res += frac * super::top_r();\n  \
    \      }\n        super::add_slope(i);\n        return res;\n    }\n};\n"
  code: "#pragma once\n\n#include \"DataStructure/Convex/SlopeTrick.hpp\"\n\n/*\n\
    reference: https://maspypy.com/slope-trick-3-slope-trick-\u306E\u51F8\u5171\u5F79\
    \ \n*/\n\ntemplate<typename T, T INF = std::numeric_limits<T>::max() / 2>\nclass\
    \ ConjugateSlopeTrick : private SlopeTrick<T, INF> {\n    using super = SlopeTrick<T,\
    \ INF>;\n    // Primal translations and window endpoints are integral.\n    static\
    \ __int128 coordinate(T x) {\n        if constexpr (std::is_floating_point_v<T>)\
    \ {\n            assert(std::trunc(x) == x && -0x1p63L <= x && x < 0x1p63L);\n\
    \        }\n        return static_cast<__int128>(x);\n    }\npublic:\n    ConjugateSlopeTrick()\
    \ : super() {}\n    using super::is_inf;\n    T f0() { return -super::top(); }\n\
    \    ConjugateSlopeTrick& add_const(T a) {\n        if (!super::negative_infinity)\
    \ super::add_const(-a);\n        return *this;\n    }\n    ConjugateSlopeTrick&\
    \ add_x_minus_a(T c, T a = 0) {\n        if (super::negative_infinity || c ==\
    \ 0) return *this;\n        auto center = coordinate(a);\n        super::add_slope(-center);\n\
    \        super::sliding_window_minimum(std::min(T(0), c), std::max(T(0), c));\n\
    \        super::add_slope(center);\n        return *this;\n    }\n    ConjugateSlopeTrick&\
    \ add_abs(T c, T a = 0) {\n        if (super::negative_infinity) return *this;\n\
    \        return add_x_minus_a(c, a).add_x_minus_a(-c, a);\n    }\n    ConjugateSlopeTrick&\
    \ add_linear(T a, T b = 0) {\n        if (!super::negative_infinity) super::shift(a).add_const(-b);\n\
    \        return *this;\n    }\n    ConjugateSlopeTrick& shift(int a) { return\
    \ super::add_slope(-static_cast<long long>(a)), *this; }\n    ConjugateSlopeTrick&\
    \ sliding_window_minimum(T a, T b) {\n        assert(a <= b);\n        if (super::negative_infinity)\
    \ return *this;\n        auto l = coordinate(a), r = coordinate(b);\n        super::add_slope(l);\n\
    \        for (auto i = l; i < r; ++i) super::add_x_minus_a(0);\n        return\
    \ *this;\n    }\n    ConjugateSlopeTrick& convolve(const std::vector<T>& g, int\
    \ base = 0) {\n        assert(!g.empty());\n        if (super::negative_infinity)\
    \ return *this;\n        add_const(g[0]);\n        for (int i = 1; i < int(g.size());\
    \ ++i) super::add_a_minus_x(g[i - 1] - g[i]);\n        if (base != 0) shift(base);\n\
    \        return *this;\n    }\n    ConjugateSlopeTrick& clear_left() { return\
    \ super::suffix_min(), *this; }\n    ConjugateSlopeTrick& clear_right() { return\
    \ super::prefix_min(), *this; }\n    T min_val(T p = 0) {\n        return -super::eval(p);\n\
    \    }\n    T eval(T x = 0) {\n        if (x == 0) return f0();\n        if (super::negative_infinity)\
    \ return INF;\n        auto left = static_cast<__int128>(super::s) - super::size_l();\n\
    \        auto right = static_cast<__int128>(super::s) + super::size_r();\n   \
    \     if (!(left <= x && x <= right)) return INF;\n        __int128 i;\n     \
    \   if constexpr (std::is_floating_point_v<T>) i = static_cast<__int128>(std::floor(x));\n\
    \        else i = static_cast<__int128>(x);\n        // Check again in integer\
    \ arithmetic at rounded floating-point endpoints.\n        if (i < left || i >\
    \ right) return INF;\n        super::add_slope(-i);\n        T res = f0();\n \
    \       if constexpr (std::is_floating_point_v<T>) {\n            T frac = x -\
    \ static_cast<T>(i);\n            if (frac) res += frac * super::top_r();\n  \
    \      }\n        super::add_slope(i);\n        return res;\n    }\n};\n"
  dependsOn:
  - DataStructure/Convex/SlopeTrick.hpp
  isVerificationFile: false
  path: DataStructure/Convex/ConjugateSlopeTrick.hpp
  requiredBy: []
  timestamp: '2027-01-01 20:15:25+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/3_yukicoder/2114.test.cpp
documentation_of: DataStructure/Convex/ConjugateSlopeTrick.hpp
layout: document
title: Conjugate Slope Trick
---

Conjugate Slope Trick maintains a convex function $f(x)$ using its convex conjugate (Fenchel conjugate) $f^*(p) = \sup_x (px - f(x))$. 

The internal `SlopeTrick` represents $h=f^*$. Its tail slopes give the closed domain $[s-|L|,s+|R|]$ of $f$. Moving this interval away from zero makes `f0()` infinite while values elsewhere remain available. If $h$ is identically $-\infty$, the domain is empty and all future primal values and minima are `INF`.

This enables efficient operations like min-convolution (which corresponds to addition in the conjugate domain) and additions of certain functions like $\max(0,c(x-a))$ or $\lvert c(x-a)\rvert$ in $O(\lvert a \rvert \log n)$ time.

## Template Parameters

```cpp
template<typename T, T INF = std::numeric_limits<T>::max() / 2>
class ConjugateSlopeTrick;
```

* `T`: The coordinate and value type of the function (typically integer types like `long long` or floating-point types).
* `INF`: A value representing infinity. Defaults to `std::numeric_limits<T>::max() / 2`.

---

Primal translations, hinge centers and window endpoints are integral coordinates in the signed 64-bit range. The stored residual slope, including during translations to a hinge center, must fit in `long long`. Costs and hinge weights can be fractional with floating-point `T`. Finite intermediate values must be representable as described in `SlopeTrick`.

## Constructor

```cpp
ConjugateSlopeTrick();
```

* $O(1)$ time

Constructs an empty `ConjugateSlopeTrick` object representing the following function:

$$f(x) = \begin{cases} 0 & x = 0 \\ \infty & x \neq 0 \end{cases}$$

---

## is_inf

```cpp
bool is_inf(T v);
```

* $O(1)$ time

Checks if a value `v` is infinity (either greater than or equal to `INF` or less than or equal to `-INF`).

---

## f0

```cpp
T f0();
```

* $O(1)$ time

Returns $f(0)=-\inf_p h(p)$, or `INF` when zero lies outside the domain.

---

## add_const

```cpp
ConjugateSlopeTrick& add_const(T a);
```

* $O(1)$ time

Adds a constant $a$ to the function: $f(x) \leftarrow f(x) + a$.

---

## add_x_minus_a

```cpp
ConjugateSlopeTrick& add_x_minus_a(T c, T a = 0);
```

* $O(\lvert a\rvert\log N)$ time

Adds the function $\max(0, c(x - a))$ to the function.

---

## add_abs

```cpp
ConjugateSlopeTrick& add_abs(T c, T a = 0);
```

* $O(\lvert a\rvert\log N)$ time

Adds $\lvert c\rvert\lvert x - a\rvert$ to the function. Equivalent to `add_x_minus_a(c, a).add_x_minus_a(-c, a)`.

---

## add_linear

```cpp
ConjugateSlopeTrick& add_linear(T a, T b = 0);
```

* $O(1)$ time

Adds a linear term $ax + b$ to the function.

---

## shift

```cpp
ConjugateSlopeTrick& shift(int a);
```

* $O(\lvert a\rvert \log N)$ time, where $N$ is the number of slope changes in the conjugate function.

Translates the function by $-a$, giving $f_{\rm new}(x)=f_{\rm old}(x+a)$. For example, `shift(-1)` moves the initial singleton from 0 to 1.

---

## sliding_window_minimum

```cpp
ConjugateSlopeTrick& sliding_window_minimum(T a, T b);
```

* $O((\lvert a\rvert + \lvert b\rvert) \log N)$ time, where $N$ is the number of slope changes in the conjugate function.

Replaces $f(x)$ with $g(x) = \min_{x - b \le y \le x - a} f(y)$. Requires $a \le b$.

---

## convolve

```cpp
ConjugateSlopeTrick& convolve(const std::vector<T>& g, int base = 0);
```

* $O((\lvert g\rvert + |\mathrm{base}|)\log(N+2))$ time, where $N$ is the number of slope changes in the conjugate function.

Computes the min-convolution $f(x) \leftarrow \min_{i} (f(x + i + \text{base}) + g[i])$. This specifies the values on the integer grid, extended linearly between grid points. The sequence $g$ must be nonempty and convex (i.e., $g[i+1] - g[i] \ge g[i] - g[i-1]$).

---

## clear_left

```cpp
ConjugateSlopeTrick& clear_left();
```

* $O(N_L)$ time, where $N_L$ is the number of slope changes on the left.

Restricts the primal domain to $x\ge 0$, preserving values there. An empty intersection gives the absorbing empty domain.

---

## clear_right

```cpp
ConjugateSlopeTrick& clear_right();
```

* $O(N_R)$ time, where $N_R$ is the number of slope changes on the right.

Restricts the primal domain to $x\le 0$, preserving values there. An empty intersection gives the absorbing empty domain.

---

## min_val

```cpp
T min_val(T p = 0);
```

* $O(N \log N)$ time

Computes the minimum value of $f(x) - px$ over all $x$, which is $-f^*(p)$. Note that this operation evaluates the internal SlopeTrick at $p$.

---

## eval

```cpp
T eval(T x);
```

* $O(\lvert x\rvert \log N)$ time

Returns `INF` outside the domain. Inside it, returns $f(x)$. For floating-point queries the function is linear between adjacent integer coordinates.
