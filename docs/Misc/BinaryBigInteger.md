---
title: BinaryBigInteger
documentation_of: ../../Misc/BinaryBigInteger.hpp
---

Signed arbitrary-precision integers with base $2^{32}$ limbs. The arithmetic interface follows `BigInteger`; string construction and stream I/O default to hexadecimal. Decimal conversion is available for occasional use, without depending on the decimal BigInteger template.

## Representation

```cpp
using bint = BinaryBigInteger;
static constexpr int LOG = 32;
static constexpr std::uint64_t MOD = 1ULL << LOG;
int sgn;
std::vector<std::uint32_t> dat;
```

`sgn` is -1, 0, or 1. `dat` stores the absolute value in little-endian order. Zero has `sgn == 0` and an empty vector; a nonzero value has no leading zero limbs. Each limb stores 32 bits, or eight hexadecimal digits. `MOD` needs a 64-bit type because $2^{32}$ does not fit in a limb.

These fields remain public for compatibility with the decimal template's interface. Preserve the representation invariants when accessing them directly.

## Constructors

```cpp
BinaryBigInteger();
BinaryBigInteger(__int128 value);
BinaryBigInteger(const std::string &value, int base = 16);
```

The default constructor creates zero. The integer constructor supports the entire signed `__int128` range.

The string constructor accepts base 16 or 10, with an optional leading `-` or `+` and leading zeroes. Hexadecimal input accepts either letter case, without a `0x` prefix. Strings must contain at least one digit valid for the selected base.

Hexadecimal parsing is linear in the string length. Decimal parsing accumulates blocks of nine digits using scalar multiplication and has quadratic worst-case cost. Use it for occasional conversion rather than bulk decimal I/O.

## Comparisons

```cpp
bool operator<(const BinaryBigInteger &p) const;
bool operator>(const BinaryBigInteger &p) const;
bool operator<=(const BinaryBigInteger &p) const;
bool operator>=(const BinaryBigInteger &p) const;
bool operator==(const BinaryBigInteger &p) const;
bool operator!=(const BinaryBigInteger &p) const;
```

Compare signed values. Worst-case time is linear in the number of limbs.

## Unary minus

```cpp
BinaryBigInteger operator-() const;
```

Returns a copy with its sign reversed. Zero remains zero. Time is linear in the number of limbs because the digit vector is copied.

## Addition and subtraction

```cpp
BinaryBigInteger operator+(const BinaryBigInteger &p) const;
BinaryBigInteger operator-(const BinaryBigInteger &p) const;
BinaryBigInteger &operator+=(const BinaryBigInteger &p);
BinaryBigInteger &operator-=(const BinaryBigInteger &p);
```

Compute signed sums and differences in linear time. Compound assignments return a reference to the left operand. Self-aliasing operations such as `a += a` and `a -= a` are supported. Carries and borrows use 32-bit limb truncation and 64-bit intermediates.

## Multiplication

```cpp
BinaryBigInteger operator*(const BinaryBigInteger &p) const;
BinaryBigInteger &operator*=(const BinaryBigInteger &p);
```

Compute the signed product. Multiplication dispatches between scalar multiplication, schoolbook multiplication with a short side, and exact three-prime NTT/CRT. Squaring uses one forward NTT per prime instead of two. Self-aliasing `a *= a` is supported.

Schoolbook multiplication uses 64-bit multiply-adds with a carry after each product; the maximum intermediate is $2^{64}-1$. Large products use 128-bit CRT reconstruction and shift by 32 bits when propagating carries.

The NTT result length must fit the common transform limit $2^{24}$. Raw convolution coefficients must also be smaller than $P=167772161\cdot469762049\cdot754974721$:

$$
\min(n,m)(2^{32}-1)^2 < P.
$$

Both limits are guarded by assertions and cover the Library Checker hex integer limits. Unlike base $10^9$, satisfying the transform-length limit alone does not establish this coefficient bound for full-width 32-bit limbs.

## Quotient and remainder

```cpp
std::pair<BinaryBigInteger, BinaryBigInteger> divmod(const BinaryBigInteger &b) const;
std::pair<BinaryBigInteger, BinaryBigInteger> divmod(const BinaryBigInteger &a, const BinaryBigInteger &b);
```

Both forms return `{quotient, remainder}`. The first divides the current value by `b`; the second divides `a` by `b`. Use `divmod` when both results are needed.

Division truncates toward zero. For a nonzero divisor, $a=qb+r$ and $|r|<|b|$; a nonzero remainder has the dividend's sign. For example, `divmod(BinaryBigInteger(-17), BinaryBigInteger(5))` returns a quotient of -3 and a remainder of -2. Division by zero violates a precondition and is guarded by an assertion.

Single-limb division takes $O(n)$ time. Short divisors or short quotients use normalized schoolbook division in $O(mk)$, where $m$ is the divisor length and $k$ is the quotient length. Large division uses a precision-doubling integer Newton reciprocal with cost $O(M(n))$ under the usual multiplication scaling assumption.

Normalization uses bit shifts to set the divisor's highest bit. The reciprocal stays below its exact value with absolute error less than 2 at its current scale. A guard limb bounds the refinement error; the final quotient needs at most one correction. The multiplication limits also apply to division's internal products.

## Division and remainder operators

```cpp
BinaryBigInteger operator/(const BinaryBigInteger &p) const;
BinaryBigInteger operator%(const BinaryBigInteger &p) const;
BinaryBigInteger &operator/=(const BinaryBigInteger &p);
BinaryBigInteger &operator%=(const BinaryBigInteger &p);
```

Return or assign the quotient or remainder from `divmod`. The divisor must be nonzero. Compound assignments return a reference to the left operand and support self-aliasing.

## Bit shifts

```cpp
BinaryBigInteger operator<<(int bits) const;
BinaryBigInteger operator>>(int bits) const;
BinaryBigInteger &operator<<=(int bits);
BinaryBigInteger &operator>>=(int bits);
```

`bits` must be nonnegative. Left shift multiplies by $2^{bits}$. Right shift is an arithmetic shift: it computes $\lfloor a/2^{bits}\rfloor$, so `BinaryBigInteger(-5) >> 1` is -3. This differs from division's truncation toward zero for negative values.

Left shift takes $O(n+bits/32)$ time; right shift takes $O(n)$ time in the worst case. Compound assignments return a reference to the left operand.

## String conversion

```cpp
std::string to_string(int base = 16) const;
```

Accepts base 16 or 10. Returns canonical notation without leading zeroes, a leading `+`, or a base prefix. Zero is `"0"`. Hexadecimal output uses uppercase letters and takes linear time in the output length, matching Library Checker's format.

Decimal output repeatedly divides by $10^9$ and has quadratic worst-case cost. It is intended for occasional conversion. For example, `BinaryBigInteger("FF").to_string(10)` returns `"255"`, and `BinaryBigInteger("255", 10).to_string()` returns `"FF"`.

## Stream input and output

```cpp
std::istream &operator>>(std::istream &is, BinaryBigInteger &p);
std::ostream &operator<<(std::ostream &os, const BinaryBigInteger &p);
```

Extraction reads one hexadecimal token. If reading the token fails, the previous value is unchanged. Insertion writes canonical uppercase hexadecimal notation. Stream base manipulators do not change this format; use the explicit string conversion interface for decimal I/O. Both operators return the stream reference.

## Conversion to long long

```cpp
long long to_ll() const;
```

Returns the low 64 bits as a signed `long long`, ignoring overflow. This is not a checked conversion. It reads at most two limbs and takes constant time.

## Swap

```cpp
void swap(BinaryBigInteger &p);
```

Exchanges signs and digit vectors in constant time.

## Digit-vector multiplication

```cpp
std::vector<std::uint32_t> convolve(
    const std::vector<std::uint32_t> &a,
    const std::vector<std::uint32_t> &b);
```

Multiplies nonnegative, normalized base-$2^{32}$ digit vectors. Returns the carried product, not raw convolution coefficients. Uses the same multiplication paths and limits as `operator*`.
