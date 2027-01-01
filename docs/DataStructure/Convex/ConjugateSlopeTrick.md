---
title: Conjugate Slope Trick
documentation_of: ../../../DataStructure/Convex/ConjugateSlopeTrick.hpp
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
