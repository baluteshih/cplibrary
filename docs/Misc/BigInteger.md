---
title: BigInteger
documentation_of: ../../Misc/BigInteger.hpp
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
