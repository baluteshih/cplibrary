#pragma once

#include "Numeric/Modint.hpp"
#include "Polynomial/NTT.hpp"
#include "Numeric/crt.hpp"
#include "Numeric/barrett.hpp"

// Representation: https://maspypy.github.io/library/bigint/base.hpp
struct BigInteger {
    static constexpr long long TEN[] = {
        1LL, 10LL, 100LL, 1000LL, 10000LL, 100000LL, 1000000LL,
        10000000LL, 100000000LL, 1000000000LL, 10000000000LL,
        100000000000LL, 1000000000000LL, 10000000000000LL,
        100000000000000LL, 1000000000000000LL, 10000000000000000LL,
        100000000000000000LL, 1000000000000000000LL,
    };
    static constexpr int LOG = 9;
    static constexpr int MOD = TEN[LOG];
    using bint = BigInteger;
    int sgn = 0;
    std::vector<int> dat;

private:
    using digits = std::vector<int>;
    static void trim(digits &a) {
        while (!a.empty() && a.back() == 0) a.pop_back();
    }
    static int compare_abs(const digits &a, const digits &b) {
        if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;
        for (int i = int(a.size()) - 1; i >= 0; --i)
            if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
        return 0;
    }
    static void add_abs(digits &a, const digits &b) {
        int m = int(b.size()), n = std::max(int(a.size()), m), carry = 0;
        a.resize(n + 1);
        for (int i = 0; i < n; ++i) {
            int x = a[i] + (i < m ? b[i] : 0) + carry;
            carry = x >= MOD;
            a[i] = x - carry * MOD;
        }
        a[n] = carry;
        if (!carry) a.pop_back();
    }
    // Requires a >= b. Both add_abs and sub_abs permit a and b to alias.
    static void sub_abs(digits &a, const digits &b) {
        int borrow = 0;
        for (int i = 0; i < int(a.size()); ++i) {
            int x = a[i] - (i < int(b.size()) ? b[i] : 0) - borrow;
            borrow = x < 0;
            a[i] = x + borrow * MOD;
        }
        assert(!borrow);
        trim(a);
    }
    static void increment(digits &a) {
        for (int &x : a) {
            if (++x < MOD) return;
            x = 0;
        }
        a.push_back(1);
    }
    static digits mul_digit(const digits &a, int b) {
        if (a.empty() || !b) return {};
        if (b == 1) return a;
        digits c(a.size() + 1);
        unsigned long long carry = 0;
        for (int i = 0; i < int(a.size()); ++i) {
            carry += 1ULL * a[i] * b;
            c[i] = carry % MOD;
            carry /= MOD;
        }
        c.back() = carry;
        trim(c);
        return c;
    }
    // Divides in place and returns the remainder; 1 <= b < MOD.
    static int div_digit(digits &a, int b) {
        if (b == 1) return 0;
        barrett divider(b);
        unsigned long long rem = 0;
        for (int i = int(a.size()) - 1; i >= 0; --i) {
            auto [q, r] = divider.divmod(rem * MOD + a[i]);
            a[i] = q;
            rem = r;
        }
        trim(a);
        return rem;
    }
    static digits mul_naive(const digits &a, const digits &b) {
        std::vector<unsigned long long> prod(a.size() + b.size());
        constexpr unsigned long long limit = 4ULL * MOD * MOD;
        for (int i = 0; i < int(b.size()); ++i) {
            for (int j = 0; j < int(a.size()); ++j) {
                auto &x = prod[i + j];
                x += 1ULL * a[j] * b[i];
                if (x >= limit) x -= limit, prod[i + j + 1] += 4ULL * MOD;
            }
        }
        digits c(prod.size());
        unsigned long long carry = 0;
        for (int i = 0; i < int(prod.size()); ++i) {
            carry += prod[i];
            c[i] = carry % MOD;
            carry /= MOD;
        }
        assert(!carry);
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
        x.resize(std::bit_ceil((unsigned int)size));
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
        auto c0 = mul_ntt<p0>(a, b);
        auto c1 = mul_ntt<p1>(a, b);
        auto c2 = mul_ntt<p2>(a, b);
        digits c(c0.size());
        c.reserve(a.size() + b.size());
        unsigned __int128 carry = 0;
        for (int i = 0; i < int(c.size()); ++i) {
            carry += CRT3<unsigned __int128, p0, p1, p2>(c0[i].val(), c1[i].val(), c2[i].val());
            c[i] = carry % MOD;
            carry /= MOD;
        }
        while (carry) c.push_back(carry % MOD), carry /= MOD;
        trim(c);
        return c;
    }
    static std::pair<digits, digits> div_naive(const digits &a, const digits &b) {
        if (compare_abs(a, b) < 0) return {{}, a};
        if (b.size() == 1) {
            digits q = a;
            int r = div_digit(q, b[0]);
            return {std::move(q), r ? digits{r} : digits{}};
        }
        int n = int(a.size()), m = int(b.size()), norm = MOD / (b.back() + 1);
        digits x = mul_digit(a, norm), y = mul_digit(b, norm), q(n - m + 1);
        x.resize(n + 1);
        barrett divider(y.back());
        for (int j = n - m; j >= 0; --j) {
            unsigned long long top = 1ULL * x[j + m] * MOD + x[j + m - 1];
            unsigned long long estimate = std::min(divider.floor(top), (unsigned long long)MOD - 1);
            unsigned long long rem = top - estimate * y.back();
            while (rem < MOD && estimate * y[m - 2] > rem * MOD + x[j + m - 2]) {
                --estimate;
                rem += y.back();
            }
            unsigned long long borrow = 0;
            for (int i = 0; i < m; ++i) {
                unsigned long long product = estimate * y[i] + borrow;
                long long value = x[j + i] - (long long)(product % MOD);
                x[j + i] = value + (value < 0 ? MOD : 0);
                borrow = product / MOD + (value < 0);
            }
            long long last = x[j + m] - (long long)borrow;
            if (last < 0) {
                --estimate;
                int carry = 0;
                for (int i = 0; i < m; ++i) {
                    int value = x[j + i] + y[i] + carry;
                    carry = value >= MOD;
                    x[j + i] = value - carry * MOD;
                }
                last += carry;
            }
            assert(last == 0);
            x[j + m] = last;
            q[j] = estimate;
        }
        x.resize(m);
        trim(x);
        div_digit(x, norm);
        trim(q);
        return {std::move(q), std::move(x)};
    }
    static void drop(digits &a, int k) {
        a.erase(a.begin(), a.begin() + std::min<size_t>(k, a.size()));
    }
    // b is normalized: MOD/2 <= b.back(). Returns z with
    // 0 <= MOD^(b.size()+precision)/b - z < 2.
    static digits reciprocal(const digits &b, int precision) {
        int k = std::min(32, precision), m = int(b.size());
        digits power(m + k + 1);
        power.back() = 1;
        digits z = div_naive(power, b).first;
        while (k < precision) {
            int next = std::min(precision, 2 * k - 1), d = std::min(m, 2 * k + 1);
            digits top(b.end() - d, b.end());
            digits square = mul_abs(z, z), correction = mul_abs(square, top);
            bool rounded = std::any_of(correction.begin(), correction.begin() + std::min<size_t>(d, correction.size()), [](int x) { return x != 0; });
            drop(correction, d);
            if (rounded) increment(correction);
            increment(correction); // Keep the reciprocal below the exact value.
            digits refined(k + z.size() + 1);
            int carry = 0;
            for (int i = 0; i < int(z.size()); ++i) {
                int value = z[i] * 2 + carry;
                carry = value >= MOD;
                refined[k + i] = value - carry * MOD;
            }
            refined.back() = carry;
            trim(refined);
            sub_abs(refined, correction);
            // One guard limb bounds the next error by 1 + 6/MOD < 2.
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
        int norm = MOD / (b.back() + 1);
        digits x = mul_digit(a, norm), y = mul_digit(b, norm);
        int precision = int(x.size() - y.size()) + 2;
        digits inverse = reciprocal(y, precision), q = mul_abs(x, inverse);
        drop(q, int(y.size()) + precision);
        digits product = mul_abs(y, q);
        sub_abs(x, product);
        if (compare_abs(x, y) >= 0) increment(q), sub_abs(x, y);
        assert(compare_abs(x, y) < 0);
        div_digit(x, norm);
        return {std::move(q), std::move(x)};
    }
    BigInteger(int sign, digits value) : sgn(value.empty() ? 0 : sign), dat(std::move(value)) {}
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

public:
    BigInteger() = default;
    BigInteger(__int128 value) : sgn((value > 0) - (value < 0)) {
        unsigned __int128 magnitude = value;
        if (value < 0) magnitude = -magnitude;
        while (magnitude) dat.push_back(magnitude % MOD), magnitude /= MOD;
    }
    BigInteger(const std::string &s) {
        assert(!s.empty());
        int begin = s[0] == '-' || s[0] == '+';
        assert(begin < int(s.size()));
        sgn = s[0] == '-' ? -1 : 1;
        dat.reserve((s.size() - begin + LOG - 1) / LOG);
        for (int end = int(s.size()); end > begin; end -= LOG) {
            int value = 0;
            for (int i = std::max(begin, end - LOG); i < end; ++i) value = value * 10 + s[i] - '0';
            dat.push_back(value);
        }
        trim(dat);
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
    void swap(bint &p) {
        std::swap(sgn, p.sgn);
        dat.swap(p.dat);
    }
    digits convolve(const digits &a, const digits &b) { return mul_abs(a, b); }
    std::string to_string() const {
        if (!sgn) return "0";
        std::string s(dat.size() * LOG + (sgn < 0), '\0');
        char *out = s.data();
        if (sgn < 0) *out++ = '-';
        out = std::to_chars(out, out + LOG, dat.back()).ptr;
        for (int i = int(dat.size()) - 2; i >= 0; --i) {
            char buffer[LOG];
            int size = std::to_chars(buffer, buffer + LOG, dat[i]).ptr - buffer;
            std::fill_n(out, LOG - size, '0');
            std::copy_n(buffer, size, out + LOG - size);
            out += LOG;
        }
        s.resize(out - s.data());
        return s;
    }
    friend std::istream &operator>>(std::istream &is, bint &p) {
        std::string s;
        if (is >> s) p = bint(s);
        return is;
    }
    friend std::ostream &operator<<(std::ostream &os, const bint &p) { return os << p.to_string(); }
    // Low 64 bits, ignoring overflow.
    long long to_ll() const {
        unsigned long long x = 0;
        for (int i = int(dat.size()) - 1; i >= 0; --i) x = MOD * x + dat[i];
        return static_cast<long long>(sgn < 0 ? -x : x);
    }
};
