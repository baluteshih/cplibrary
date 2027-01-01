---
title: General Slope Trick
documentation_of: ../../../DataStructure/Convex/GeneralSlopeTrick.hpp
---

Maintains a convex piecewise linear function on a closed interval, a ray, or the whole real line. Breakpoints and slopes are integral. A point and the empty domain are also supported.

Use `GeneralSlopeTrick` for large weights, explicit domain constraints, convex conjugation, or branching versions. The heap-based `SlopeTrick` has a cheaper $O(1)$ minimum query for unit-weight updates.

## Usage

```cpp
using F = GeneralSlopeTrick<>;
auto f = F::point();                       // only x = 0 is feasible
f.sliding_window_minimum(-2, 4);           // zero on [-2, 4]
f.add_abs(1, 1000000000).add_linear(3);
assert(f.top() == 3 && f.eval(2) == 1000000006);
assert(f.top_interval() == std::pair(1LL, 1LL));
```

```cpp
template<typename T = long long, typename Sum = __int128,
         template<typename> class Allocator = DefaultAllocator, bool persistent = false>
class GeneralSlopeTrick;
```

Both numeric types must be signed integers. Coordinates, slopes, weights and total coordinate and slope spans must fit `T`. Costs, areas, products and intermediate sums must fit `Sum`. The number of stored steps must fit `int`. Choose `long long` for `Sum` when that range suffices.

## Versions

```cpp
using P = GeneralSlopeTrick<long long, __int128, DefaultAllocator, true>;
P base;
base.add_abs(2, 3);
auto left = base, right = base;
left.restrict_right(0);
right.shift(4);
assert(base.eval(2) == 0 && left.top() == 6 && right.eval(6) == 0);
```

Every update modifies its receiver and returns a reference to it. Copy a version before updating to retain the original. Any version can be used as the starting point for another branch.

* With `persistent = true`, copying takes $O(1)$ time and space. Nodes are shared until a path changes. A single hinge or domain cut allocates $O(\log n)$ nodes in expectation.
* With `persistent = false`, copying takes $O(n)$ time and space. Moving a version takes $O(1)$ in either mode.
* All queries are read-only and allocate no nodes. The tree releases nodes through `Allocator::deallocate` when their last reference disappears. Add $O(k)$ time to any operation that releases $k$ nodes, including a cut, assignment or destruction. `PoolAllocator` ignores deallocations.

Here $n$ is the number of stored horizontal and vertical steps. All logarithmic bounds are expected and use $\log(n+2)$. Weight magnitudes do not affect the number of steps.

## Construction and queries

| Method | Result | Time |
|---|---|---|
| `GeneralSlopeTrick()` | Zero everywhere | $O(1)$ |
| `point(a = 0, value = 0)` | Constant `value` at $a$ only | $O(1)$ |
| `interval(l, r, value = 0)` | Constant `value` for $l\le x\le r$, empty if $l>r$ | $O(1)$ |
| `empty()` | Whether the domain is empty | $O(1)$ |
| `domain()` | Closed domain endpoints as `std::pair<T, T>` | $O(1)$ |
| `eval(x = 0)` | $f(x)$ as `Sum` | $O(\log n)$ |
| `min_val(p = 0)` | $\inf_x (f(x)-px)$ as `Sum` | $O(\log n)$ |
| `top()` | Shorthand for `min_val(0)` | $O(\log n)$ |
| `top_interval(p = 0)` | Closed interval minimizing $f(x)-px$ | $O(\log n)$ |

`point` and `interval` are static factories. An unbounded endpoint is reported as `-X_INF` or `X_INF`. The empty interval is `{X_INF, -X_INF}`. Values outside the domain are `INF`. An empty function has minimum `INF`. If the infimum is $-\infty$, `min_val` returns `-INF`. In either infinite case `top_interval` returns the empty interval.

`X_INF` and `INF` are half the maximum of `T` and `Sum` respectively. They are output markers. Keep finite outputs strictly between the corresponding markers to distinguish them from infinity. The tree stores finite steps only.

## Updates

| Method | New function or domain | Time |
|---|---|---|
| `add_const(b)` | $f(x)+b$ | $O(1)$ |
| `add_linear(a, b = 0)` | $f(x)+ax+b$ | $O(1)$ |
| `shift(a)` | $f(x-a)$ | $O(1)$ |
| `conjugate()` | $f^{\ast}(p)=\sup_x(px-f(x))$ | $O(1)$ |
| `add_x_minus_a(a, w = 1)` | $f(x)+w\max(0,x-a)$ | $O(\log n)$ |
| `add_a_minus_x(a, w = 1)` | $f(x)+w\max(0,a-x)$ | $O(\log n)$ |
| `add_abs(a, w = 1)` | $f(x)+w\lvert x-a\rvert$ | $O(\log n)$ |
| `restrict_left(l)` | Keep $x\ge l$ | $O(\log n)$ |
| `restrict_right(r)` | Keep $x\le r$ | $O(\log n)$ |
| `restrict_domain(l, r)` | Keep $l\le x\le r$ | $O(\log n)$ |
| `sliding_window_minimum(a, b)` | $\inf_{a\le t\le b} f(x-t)$ | $O(\log n)$ |
| `prefix_min()` | $\inf_{t\le x} f(t)$ | $O(\log n)$ |
| `suffix_min()` | $\inf_{t\ge x} f(t)$ | $O(\log n)$ |

The hinge methods take the center first and require $w\ge 0$. A sliding window requires $a\le b$.

### Combining functions

```cpp
f += g;                     // pointwise sum
f.convolve(std::move(g));   // infimal convolution, consuming g
```

Pointwise addition intersects the domains. Infimal convolution computes $\inf_t (f(x-t)+g(t))$ on the sum of the domains. The first operation inserts slope jumps from the smaller tree into the larger tree. The second uses $(f^{\ast}+g^{\ast})^{\ast}$. A sliding window is convolution with a function equal to zero on the window and $+\infty$ elsewhere.

For step counts $m\le n$, either operation takes expected $O((m+1)\log(n+2))$ time, plus any copying and reclamation. Both take `g` by value. In nonpersistent mode, use `std::move(g)` if the caller can give up `g` to avoid a deep copy.

### Infinite values

A finite function can have infimum $-\infty$ and regain a finite minimum after an update. For instance, `f.add_linear(1)` starting from zero has no minimum, and `f.add_linear(-1)` restores the zero function. Taking `prefix_min()` on the increasing line instead gives $-\infty$ everywhere. Finite additions preserve this value on the remaining domain. Conjugating an empty function gives $-\infty$ everywhere. Conjugating a function taking $-\infty$ anywhere gives the empty function.

## Representation

An implicit Treap stores the monotone path of $(x,p)$ with $p\in\partial f(x)$. Horizontal steps follow a linear piece, vertical steps record a slope jump. Each subtree stores its horizontal span $d_x$, vertical span $d_p$, step count and signed area relative to the starting slope. Concatenating two paths gives

$$A_{12}=A_1+A_2+d_{p,1}d_{x,2}.$$

A prefix search by coordinate evaluates the function. A prefix search by slope finds a minimum of $f(x)-px$. Conjugation exchanges the axes, changes the starting value to $xp-f(x)$, and reads the area as $d_xd_p-A$. The tree itself is unchanged.
