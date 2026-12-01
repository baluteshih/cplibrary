#pragma once

#include "Numeric/Modint.hpp"
#include "Polynomial/NTT.hpp"
#include "Numeric/crt.hpp"
#include "Numeric/barrett.hpp"

struct BinaryBigInteger {
    static constexpr int LOG = 32;
    static constexpr std::uint64_t MOD = 1ULL << LOG;
    using bint = BinaryBigInteger;
    int sgn = 0;
    std::vector<std::uint32_t> dat;

private:
    using u32 = std::uint32_t;
    using u64 = std::uint64_t;
    using digits = std::vector<u32>;
    static void trim(digits &a) {
        while (!a.empty() && !a.back()) a.pop_back();
    }
    static int compare_abs(const digits &a, const digits &b) {
        if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;
        for (int i = int(a.size()) - 1; i >= 0; --i)
            if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
        return 0;
    }
    // Carry stays separate so the operands may alias.
    static void add_abs(digits &a, const digits &b) {
        int m = int(b.size()), n = std::max(int(a.size()), m);
        a.resize(n + 1);
        u64 carry = 0;
        for (int i = 0; i < n; ++i) {
            carry += u64(a[i]) + (i < m ? b[i] : 0);
            a[i] = u32(carry);
            carry >>= LOG;
        }
        a[n] = u32(carry);
        if (!carry) a.pop_back();
    }
    // Requires a >= b; permits self-aliasing.
    static void sub_abs(digits &a, const digits &b) {
        u64 borrow = 0;
        for (int i = 0; i < int(a.size()); ++i) {
            u64 value = a[i], sub = (i < int(b.size()) ? u64(b[i]) : 0) + borrow;
            a[i] = u32(value - sub);
            borrow = value < sub;
        }
        assert(!borrow);
        trim(a);
    }
    static void increment(digits &a) {
        for (u32 &x : a) if (++x) return;
        a.push_back(1);
    }
    static void add_digit(digits &a, u32 b) {
        u64 carry = b;
        for (int i = 0; carry; ++i) {
            if (i == int(a.size())) a.push_back(0);
            carry += a[i];
            a[i] = u32(carry);
            carry >>= LOG;
        }
    }
    static digits mul_digit(const digits &a, u32 b) {
        if (a.empty() || !b) return {};
        if (b == 1) return a;
        digits c(a.size() + 1);
        u64 carry = 0;
        for (int i = 0; i < int(a.size()); ++i) {
            carry += u64(a[i]) * b;
            c[i] = u32(carry);
            carry >>= LOG;
        }
        c.back() = u32(carry);
        trim(c);
        return c;
    }
    static u32 div_digit(digits &a, u32 b) {
        if (b == 1) return 0;
        barrett divider(b);
        u64 rem = 0;
        for (int i = int(a.size()) - 1; i >= 0; --i) {
            // Input < b * 2^32; the Barrett correction product fits in u64.
            auto [q, r] = divider.divmod((rem << LOG) | a[i]);
            a[i] = u32(q);
            rem = r;
        }
        trim(a);
        return u32(rem);
    }
    static digits mul_naive(const digits &a, const digits &b) {
        digits c(a.size() + b.size());
        for (int i = 0; i < int(b.size()); ++i) {
            u64 carry = 0;
            for (int j = 0; j < int(a.size()); ++j) {
                // (2^32-1)^2 + 2*(2^32-1) == 2^64-1.
                carry += u64(a[j]) * b[i] + c[i + j];
                c[i + j] = u32(carry);
                carry >>= LOG;
            }
            c[i + a.size()] = u32(carry);
        }
        trim(c);
        return c;
    }
    template<int P>
    static auto mul_ntt(const digits &a, const digits &b) {
        using mint = static_modint<P>;
        std::vector<mint> x(a.begin(), a.end());
        if (&a != &b)
            return NTT<mint>::convolution(std::move(x), std::vector<mint>(b.begin(), b.end()));
        int size = int(a.size() + b.size() - 1);
        unsigned int length = std::bit_ceil((unsigned int)size);
        assert(length <= NTT<mint>::ntt_max_limit);
        x.resize(length);
        NTT<mint>::ntt(x);
        for (auto &v : x) v *= v;
        NTT<mint>::ntt(x, true);
        x.resize(size);
        return x;
    }
    static digits mul_abs(const digits &a, const digits &b) {
        if (a.empty() || b.empty()) return {};
        if (b.size() == 1) return mul_digit(a, b[0]);
        if (a.size() == 1) return mul_digit(b, a[0]);
        if (std::min(a.size(), b.size()) <= 128)
            return a.size() < b.size() ? mul_naive(b, a) : mul_naive(a, b);
        constexpr int p0 = 167772161, p1 = 469762049, p2 = 754974721;
        assert((unsigned __int128)std::min(a.size(), b.size()) * (MOD - 1) * (MOD - 1) < (unsigned __int128)p0 * p1 * p2);
        auto c0 = mul_ntt<p0>(a, b);
        auto c1 = mul_ntt<p1>(a, b);
        auto c2 = mul_ntt<p2>(a, b);
        digits c(c0.size());
        c.reserve(a.size() + b.size());
        unsigned __int128 carry = 0;
        for (int i = 0; i < int(c.size()); ++i) {
            carry += CRT3<unsigned __int128, p0, p1, p2>(c0[i].val(), c1[i].val(), c2[i].val());
            c[i] = u32(carry);
            carry >>= LOG;
        }
        while (carry) c.push_back(u32(carry)), carry >>= LOG;
        trim(c);
        return c;
    }
    static digits shift_left(const digits &a, int bits) {
        if (a.empty()) return {};
        int words = bits / LOG, shift = bits % LOG;
        digits c(a.size() + words + (shift != 0));
        u64 carry = 0;
        for (int i = 0; i < int(a.size()); ++i) {
            u64 value = (u64(a[i]) << shift) | carry;
            c[i + words] = u32(value);
            carry = value >> LOG;
        }
        if (shift) c.back() = u32(carry);
        trim(c);
        return c;
    }
    static digits shift_right(const digits &a, int bits) {
        int words = bits / LOG, shift = bits % LOG;
        if (words >= int(a.size())) return {};
        digits c(a.size() - words);
        for (int i = 0; i < int(c.size()); ++i) {
            u64 value = a[i + words] >> shift;
            if (shift && i + words + 1 < int(a.size())) value |= u64(a[i + words + 1]) << (LOG - shift);
            c[i] = u32(value);
        }
        trim(c);
        return c;
    }
    static std::pair<digits, digits> div_naive(const digits &a, const digits &b) {
        if (compare_abs(a, b) < 0) return {{}, a};
        if (b.size() == 1) {
            digits q = a;
            u32 r = div_digit(q, b[0]);
            return {std::move(q), r ? digits{r} : digits{}};
        }
        int n = int(a.size()), m = int(b.size()), shift = std::countl_zero(b.back());
        digits x = shift_left(a, shift), y = shift_left(b, shift), q(n - m + 1);
        x.resize(n + 1);
        barrett divider(y.back());
        for (int j = n - m; j >= 0; --j) {
            u64 estimate, rem;
            assert(x[j + m] <= y.back());
            if (x[j + m] == y.back()) {
                estimate = MOD - 1;
                rem = u64(x[j + m - 1]) + y.back();
            } else {
                auto result = divider.divmod((u64(x[j + m]) << LOG) | x[j + m - 1]);
                estimate = result.first;
                rem = result.second;
            }
            while (rem < MOD && estimate * y[m - 2] > (rem << LOG) + x[j + m - 2]) {
                --estimate;
                rem += y.back();
            }
            u64 borrow = 0;
            for (int i = 0; i < m; ++i) {
                u64 product = estimate * y[i] + borrow, value = x[j + i];
                x[j + i] = u32(value - u32(product));
                borrow = (product >> LOG) + (value < u32(product));
            }
            long long last = (long long)x[j + m] - (long long)borrow;
            if (last < 0) {
                --estimate;
                u64 carry = 0;
                for (int i = 0; i < m; ++i) {
                    carry += u64(x[j + i]) + y[i];
                    x[j + i] = u32(carry);
                    carry >>= LOG;
                }
                last += carry;
            }
            assert(last == 0);
            x[j + m] = 0;
            q[j] = u32(estimate);
        }
        x.resize(m);
        trim(q);
        return {std::move(q), shift_right(x, shift)};
    }
    static void drop(digits &a, int k) {
        a.erase(a.begin(), a.begin() + std::min<size_t>(k, a.size()));
    }
    // Normalized b; 0 <= MOD^(b.size()+precision)/b - z < 2.
    static digits reciprocal(const digits &b, int precision) {
        int k = std::min(32, precision), m = int(b.size());
        digits power(m + k + 1);
        power.back() = 1;
        digits z = div_naive(power, b).first;
        while (k < precision) {
            int next = std::min(precision, 2 * k - 1), d = std::min(m, 2 * k + 1);
            digits top(b.end() - d, b.end());
            digits square = mul_abs(z, z), correction = mul_abs(square, top);
            bool rounded = std::any_of(correction.begin(), correction.begin() + std::min<size_t>(d, correction.size()), [](u32 x) { return x != 0; });
            drop(correction, d);
            if (rounded) increment(correction);
            increment(correction); // Round down with one guard limb.
            digits refined(k + z.size() + 1);
            u64 carry = 0;
            for (int i = 0; i < int(z.size()); ++i) {
                carry += u64(z[i]) * 2;
                refined[k + i] = u32(carry);
                carry >>= LOG;
            }
            refined.back() = u32(carry);
            trim(refined);
            sub_abs(refined, correction);
            drop(refined, 2 * k - next);
            z = std::move(refined);
            k = next;
        }
        return z;
    }
    static std::pair<digits, digits> divmod_abs(const digits &a, const digits &b) {
        assert(!b.empty());
        if (compare_abs(a, b) < 0) return {{}, a};
        if (b.size() <= 32 || a.size() - b.size() <= 32) return div_naive(a, b);
        int shift = std::countl_zero(b.back());
        digits x = shift_left(a, shift), y = shift_left(b, shift);
        int precision = int(x.size() - y.size()) + 2;
        digits inverse = reciprocal(y, precision), q = mul_abs(x, inverse);
        drop(q, int(y.size()) + precision);
        digits product = mul_abs(y, q);
        sub_abs(x, product);
        if (compare_abs(x, y) >= 0) increment(q), sub_abs(x, y);
        assert(compare_abs(x, y) < 0);
        return {std::move(q), shift_right(x, shift)};
    }
    BinaryBigInteger(int sign, digits value) : sgn(value.empty() ? 0 : sign), dat(std::move(value)) {}
    bint &add_signed(const bint &p, int sign) {
        if (!sign) return *this;
        if (!sgn) {
            dat = p.dat;
            sgn = sign;
        } else if (sgn == sign) add_abs(dat, p.dat);
        else if (compare_abs(dat, p.dat) >= 0) {
            sub_abs(dat, p.dat);
            if (dat.empty()) sgn = 0;
        } else {
            digits result = p.dat;
            sub_abs(result, dat);
            dat = std::move(result);
            sgn = sign;
        }
        return *this;
    }
    static u32 hex_digit(char c) {
        if ('0' <= c && c <= '9') return c - '0';
        if ('A' <= c && c <= 'F') return c - 'A' + 10;
        assert('a' <= c && c <= 'f');
        return c - 'a' + 10;
    }

public:
    BinaryBigInteger() = default;
    BinaryBigInteger(__int128 value) : sgn((value > 0) - (value < 0)) {
        unsigned __int128 magnitude = value;
        if (value < 0) magnitude = -magnitude;
        while (magnitude) dat.push_back(u32(magnitude)), magnitude >>= LOG;
    }
    BinaryBigInteger(const std::string &s, int base = 16) {
        assert(!s.empty() && (base == 10 || base == 16));
        int begin = s[0] == '-' || s[0] == '+';
        assert(begin < int(s.size()));
        sgn = s[0] == '-' ? -1 : 1;
        if (base == 16) {
            dat.reserve((s.size() - begin + 7) / 8);
            for (int end = int(s.size()); end > begin; end -= 8) {
                u32 value = 0;
                for (int i = std::max(begin, end - 8); i < end; ++i) value = (value << 4) | hex_digit(s[i]);
                dat.push_back(value);
            }
            trim(dat);
        } else {
            int count = (int(s.size()) - begin) % 9;
            if (!count) count = 9;
            while (begin < int(s.size())) {
                u32 value = 0;
                for (int i = 0; i < count; ++i) {
                    char c = s[begin++];
                    assert('0' <= c && c <= '9');
                    value = value * 10 + c - '0';
                }
                dat = mul_digit(dat, 1000000000);
                add_digit(dat, value);
                count = 9;
            }
        }
        if (dat.empty()) sgn = 0;
    }
    bool operator<(const bint &p) const {
        if (sgn != p.sgn) return sgn < p.sgn;
        return sgn * compare_abs(dat, p.dat) < 0;
    }
    bool operator>(const bint &p) const { return p < *this; }
    bool operator<=(const bint &p) const { return !(p < *this); }
    bool operator>=(const bint &p) const { return !(*this < p); }
    bool operator==(const bint &p) const { return sgn == p.sgn && dat == p.dat; }
    bool operator!=(const bint &p) const { return !(*this == p); }
    bint &operator+=(const bint &p) { return add_signed(p, p.sgn); }
    bint &operator-=(const bint &p) { return add_signed(p, -p.sgn); }
    bint &operator*=(const bint &p) {
        int sign = sgn * p.sgn;
        dat = mul_abs(dat, p.dat);
        sgn = dat.empty() ? 0 : sign;
        return *this;
    }
    std::pair<bint, bint> divmod(const bint &p) const {
        auto [q, r] = divmod_abs(dat, p.dat);
        return {bint(sgn * p.sgn, std::move(q)), bint(sgn, std::move(r))};
    }
    friend std::pair<bint, bint> divmod(const bint &a, const bint &b) { return a.divmod(b); }
    bint &operator/=(const bint &p) { return *this = divmod(p).first; }
    bint &operator%=(const bint &p) { return *this = divmod(p).second; }
    bint operator-() const {
        bint result = *this;
        result.sgn = -result.sgn;
        return result;
    }
    bint operator+(const bint &p) const { return bint(*this) += p; }
    bint operator-(const bint &p) const { return bint(*this) -= p; }
    bint operator*(const bint &p) const { return bint(sgn * p.sgn, mul_abs(dat, p.dat)); }
    bint operator/(const bint &p) const { return divmod(p).first; }
    bint operator%(const bint &p) const { return divmod(p).second; }
    bint operator<<(int bits) const {
        assert(bits >= 0);
        return bint(sgn, shift_left(dat, bits));
    }
    bint operator>>(int bits) const {
        assert(bits >= 0);
        digits result = shift_right(dat, bits);
        if (sgn < 0) {
            int words = std::min(bits / LOG, int(dat.size())), shift = bits % LOG;
            bool lost = std::any_of(dat.begin(), dat.begin() + words, [](u32 x) { return x != 0; });
            if (words < int(dat.size()) && shift) lost |= (dat[words] & ((1U << shift) - 1)) != 0;
            if (lost) increment(result);
        }
        return bint(sgn, std::move(result));
    }
    bint &operator<<=(int bits) { return *this = *this << bits; }
    bint &operator>>=(int bits) { return *this = *this >> bits; }
    void swap(bint &p) {
        std::swap(sgn, p.sgn);
        dat.swap(p.dat);
    }
    digits convolve(const digits &a, const digits &b) { return mul_abs(a, b); }
    std::string to_string(int base = 16) const {
        assert(base == 10 || base == 16);
        if (!sgn) return "0";
        if (base == 10) {
            digits value = dat, blocks;
            while (!value.empty()) blocks.push_back(div_digit(value, 1000000000));
            std::string s = sgn < 0 ? "-" : "";
            s.reserve(blocks.size() * 9 + (sgn < 0));
            s += std::to_string(blocks.back());
            for (int i = int(blocks.size()) - 2; i >= 0; --i) {
                std::string block = std::to_string(blocks[i]);
                s.append(9 - block.size(), '0');
                s += block;
            }
            return s;
        }
        constexpr char hex[] = "0123456789ABCDEF";
        std::string s(dat.size() * 8 + (sgn < 0), '\0');
        char *out = s.data();
        if (sgn < 0) *out++ = '-';
        int top = 7;
        while (top && !(dat.back() >> (top * 4))) --top;
        for (int j = top; j >= 0; --j) *out++ = hex[(dat.back() >> (4 * j)) & 15];
        for (int i = int(dat.size()) - 2; i >= 0; --i)
            for (int j = 7; j >= 0; --j) *out++ = hex[(dat[i] >> (4 * j)) & 15];
        s.resize(out - s.data());
        return s;
    }
    friend std::istream &operator>>(std::istream &is, bint &p) {
        std::string s;
        if (is >> s) p = bint(s);
        return is;
    }
    friend std::ostream &operator<<(std::ostream &os, const bint &p) { return os << p.to_string(); }
    long long to_ll() const {
        u64 value = dat.empty() ? 0 : dat[0];
        if (dat.size() > 1) value |= u64(dat[1]) << LOG;
        return static_cast<long long>(sgn < 0 ? -value : value);
    }
};
