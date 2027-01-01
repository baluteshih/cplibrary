---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: DataStructure/Convex/ConjugateSlopeTrick.hpp
    title: Conjugate Slope Trick
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/3_yukicoder/1077.test.cpp
    title: test/3_yukicoder/1077.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/3_yukicoder/2114.test.cpp
    title: test/3_yukicoder/2114.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - "https://maspypy.com/slope-trick-1-\u89E3\u8AAC\u7DE8"
  bundledCode: "#line 2 \"DataStructure/Convex/SlopeTrick.hpp\"\n\n/*\nreference:\
    \ https://maspypy.com/slope-trick-1-\u89E3\u8AAC\u7DE8\n*/\n\ntemplate<typename\
    \ T, T INF = std::numeric_limits<T>::max() / 2>\nclass SlopeTrick {\n    using\
    \ min_heap = std::priority_queue<T, std::vector<T>, std::greater<T>>;\n    using\
    \ max_heap = std::priority_queue<T>;\n    max_heap pq_l;\n    min_heap pq_r;\n\
    \    // h(x) = c + s*x + left and right hinges. Positive s implies L is empty,\n\
    \    // negative s implies R is empty. Only finite breakpoints enter the heaps.\n\
    \    T c{};\nprotected:\n    long long s = 0;\n    bool negative_infinity = false;\n\
    \    T top_l() const { return pq_l.empty() ? -INF : pq_l.top() + add_l; }\n  \
    \  T top_r() const { return pq_r.empty() ? INF : pq_r.top() + add_r; }\n    T\
    \ pop_l() { assert(!pq_l.empty()); T res = top_l(); pq_l.pop(); return res; }\n\
    \    T pop_r() { assert(!pq_r.empty()); T res = top_r(); pq_r.pop(); return res;\
    \ }\n    void push_l(T a) { if (pq_l.empty()) add_l = 0; pq_l.push(a - add_l);\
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
    \    }\n};\n"
  code: "#pragma once\n\n/*\nreference: https://maspypy.com/slope-trick-1-\u89E3\u8AAC\
    \u7DE8\n*/\n\ntemplate<typename T, T INF = std::numeric_limits<T>::max() / 2>\n\
    class SlopeTrick {\n    using min_heap = std::priority_queue<T, std::vector<T>,\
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
    \    }\n};\n"
  dependsOn: []
  isVerificationFile: false
  path: DataStructure/Convex/SlopeTrick.hpp
  requiredBy:
  - DataStructure/Convex/ConjugateSlopeTrick.hpp
  timestamp: '2027-01-01 20:15:25+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/3_yukicoder/1077.test.cpp
  - test/3_yukicoder/2114.test.cpp
documentation_of: DataStructure/Convex/SlopeTrick.hpp
layout: document
title: Slope Trick
---

A data structure that maintains a continuous, convex, piecewise linear function $f(x)$ whose slopes are integers. It supports operations like adding absolute value functions $\lvert x-a\rvert$, adding $\max(0, x-a)$ or $\max(0, a-x)$, shifting the function, and finding the minimum value.

The function is represented as:

$$f(x) = c + sx + \sum_{l \in L} (l - x)_+ + \sum_{r \in R} (x - r)_+$$

The max-heap $L$ and min-heap $R$ contain finite breakpoints, with every left breakpoint at most every right breakpoint. The tail slopes are $s-|L|$ and $s+|R|$. The residual slope $s$ is the slope in this interval closest to zero. Thus a positive $s$ implies an empty $L$, and a negative $s$ implies an empty $R$. When $s=0$, $c$ is the minimum.

A nonzero $s$ gives a finite function with infimum $-\infty$. Subsequent changes of slope can restore a finite minimum. A separate flag represents the identically $-\infty$ function produced by a one-sided infimum. All updates preserve this latter state.

## Template Parameters

```cpp
template<typename T, T INF = std::numeric_limits<T>::max() / 2>
class SlopeTrick;
```

* `T`: The coordinate and value type of the function (typically integer types like `long long` or floating-point types).
* `INF`: A value representing infinity. Defaults to `std::numeric_limits<T>::max() / 2`.

---

Finite arithmetic (including lazy offsets and products) must fit its arithmetic types, the residual slope must fit `long long`, and heap counts must fit the public `int` size API. Use finite values strictly between the sentinels when distinguishing infinity with `is_inf`.

## Constructor

```cpp
SlopeTrick();
```

* $O(1)$ time

Constructs an empty `SlopeTrick` object representing the constant function $f(x) = 0$.

---

## is_inf

```cpp
bool is_inf(T v);
```

* $O(1)$ time

Checks if a value `v` is infinity (either greater than or equal to `INF` or less than or equal to `-INF`).

---

## size_l / size_r / size

```cpp
int size_l();
int size_r();
int size();
```

* $O(1)$ time

Returns the number of finite breakpoints in the left heap, the right heap, or both, counting multiplicities.

---

## top

```cpp
T top();
```

* $O(1)$ time

Returns the finite minimum, or `-INF` when the infimum is $-\infty$.

---

## top_interval

```cpp
std::pair<T, T> top_interval();
```

* $O(1)$ time

Returns the interval $[L, R]$ where $f(x)$ achieves its minimum value. If the interval is unbounded on one side, returns `-INF` or `INF` accordingly. Returns the empty interval `{INF, -INF}` when no finite minimum is attained.

---

## add_const

```cpp
SlopeTrick& add_const(T a);
```

* $O(1)$ time

Adds a constant $a$ to the function: $f(x) \leftarrow f(x) + a$.

---

## add_x_minus_a

```cpp
SlopeTrick& add_x_minus_a(T a);
```

* $O(\log N)$ time

Adds the function $(x - a)_+ = \max(0, x - a)$ to the function.

---

## add_a_minus_x

```cpp
SlopeTrick& add_a_minus_x(T a);
```

* $O(\log N)$ time

Adds the function $(a - x)_+ = \max(0, a - x)$ to the function.

---

## add_abs

```cpp
SlopeTrick& add_abs(T a);
```

* $O(\log N)$ time

Adds the absolute value function $\lvert x - a\rvert$ to the function. This is equivalent to calling `add_x_minus_a(a).add_a_minus_x(a)`.

---

## add_linear

```cpp
SlopeTrick& add_linear(int a, T b);
```

* $O(\lvert a\rvert \log N)$ time

Adds $ax + b$ to the function. Requires `a` to be an integer. It shifts elements between the left and right priority queues depending on the sign of `a`.

---

## shift

```cpp
SlopeTrick& shift(T a);
```

* $O(1)$ time

Translates the function horizontally: $f(x) \leftarrow f(x - a)$ (shifted by right).

---

## sliding_window_minimum

```cpp
SlopeTrick& sliding_window_minimum(T a, T b);
```

* $O(1)$ time

Replaces $f(x)$ with $g(x) = \min_{x - b \le y \le x - a} f(y)$. Requires $a \le b$.

---

## prefix_min

```cpp
SlopeTrick& prefix_min();
```

* $O(N_R)$ time, where $N_R$ is the size of the right heap.

Replaces $f(x)$ with $g(x) = \min_{y \le x} f(y)$. Positive residual slope gives the identically $-\infty$ function. Otherwise this clears the right heap.

---

## suffix_min

```cpp
SlopeTrick& suffix_min();
```

* $O(N_L)$ time, where $N_L$ is the size of the left heap.

Replaces $f(x)$ with $g(x) = \min_{y \ge x} f(y)$. Negative residual slope gives the identically $-\infty$ function. Otherwise this clears the left heap.

---

## eval

```cpp
T eval(T x);
```

* $O(N \log N)$ time

Returns `-INF` for the identically $-\infty$ function. Otherwise computes the finite value $f(x)$ at $x$, including the residual term $sx$. Note that this operation is slow because it copies the internal priority queues and drains them.
