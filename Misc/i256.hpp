#pragma once

#include <array>
#include <cstdint>
#include <istream>
#include <ostream>
#include <type_traits>
#include <utility>

struct i256 {
    using u64 = std::uint64_t;
    using u128 = unsigned __int128;
    using s128 = __int128_t;

    std::array<u64, 4> a{};

    constexpr i256() = default;

    template <class T>
    requires (std::is_integral_v<T> && sizeof(T) <= 8)
    constexpr i256(T x) {
        if constexpr (std::is_signed_v<T>) {
            s128 y = static_cast<s128>(x);
            u128 z = static_cast<u128>(y);
            a[0] = static_cast<u64>(z);
            a[1] = static_cast<u64>(z >> 64);
            a[2] = a[3] = (y < 0 ? ~u64(0) : u64(0));
        } else {
            u128 z = static_cast<u128>(x);
            a[0] = static_cast<u64>(z);
            a[1] = static_cast<u64>(z >> 64);
            a[2] = a[3] = 0;
        }
    }

    constexpr i256(s128 x) {
        u128 z = static_cast<u128>(x);
        a[0] = static_cast<u64>(z);
        a[1] = static_cast<u64>(z >> 64);
        a[2] = a[3] = (x < 0 ? ~u64(0) : u64(0));
    }

    constexpr i256(u128 x) {
        a[0] = static_cast<u64>(x);
        a[1] = static_cast<u64>(x >> 64);
        a[2] = a[3] = 0;
    }

    constexpr bool negative() const {
        return a[3] >> 63;
    }

    static constexpr u128 abs128(s128 x) {
        u128 u = static_cast<u128>(x);
        return x < 0 ? (~u + 1) : u;
    }

    // Fast exact signed 128 x 128 -> signed 256.
    static constexpr i256 mul128(s128 x, s128 y) {
        u128 ux = abs128(x), uy = abs128(y);
        u64 x0 = static_cast<u64>(ux), x1 = static_cast<u64>(ux >> 64);
        u64 y0 = static_cast<u64>(uy), y1 = static_cast<u64>(uy >> 64);

        i256 r;
        // Base-2^64 schoolbook multiplication, only 2 x 2 limbs.
        r.a = {};
        u64 xs[2] = {x0, x1}, ys[2] = {y0, y1};
        for (int i = 0; i < 2; ++i) {
            u64 c = 0;
            for (int j = 0; j < 2; ++j) {
                u128 cur = u128(xs[i]) * ys[j] + r.a[i + j] + c;
                r.a[i + j] = static_cast<u64>(cur);
                c = static_cast<u64>(cur >> 64);
            }
            int k = i + 2;
            while (c && k < 4) {
                u128 cur = u128(r.a[k]) + c;
                r.a[k] = static_cast<u64>(cur);
                c = static_cast<u64>(cur >> 64);
                ++k;
            }
        }
        if ((x < 0) != (y < 0)) r = -r;
        return r;
    }

    friend constexpr bool operator==(const i256&, const i256&) = default;

    friend constexpr bool operator<(const i256& x, const i256& y) {
        bool sx = x.negative(), sy = y.negative();
        if (sx != sy) return sx;
        for (int i = 3; i >= 0; --i)
            if (x.a[i] != y.a[i])
                return x.a[i] < y.a[i];
        return false;
    }

    friend constexpr bool operator!=(const i256& x, const i256& y) { return !(x == y); }
    friend constexpr bool operator>(const i256& x, const i256& y) { return y < x; }
    friend constexpr bool operator<=(const i256& x, const i256& y) { return !(y < x); }
    friend constexpr bool operator>=(const i256& x, const i256& y) { return !(x < y); }

    constexpr i256 operator-() const {
        i256 r;
        for (int i = 0; i < 4; ++i) r.a[i] = ~a[i];
        for (int i = 0; i < 4; ++i)
            if (++r.a[i] != 0) break;
        return r;
    }

    constexpr i256& operator+=(const i256& o) {
        u64 carry = 0;
        for (int i = 0; i < 4; ++i) {
            u128 cur = u128(a[i]) + o.a[i] + carry;
            a[i] = static_cast<u64>(cur);
            carry = static_cast<u64>(cur >> 64);
        }
        return *this;
    }

    constexpr i256& operator-=(const i256& o) {
        return *this += -o;
    }

    constexpr i256& operator*=(const i256& o) {
        std::array<u64, 4> r{};
        for (int i = 0; i < 4; ++i) {
            u64 carry = 0;
            for (int j = 0; i + j < 4; ++j) {
                u128 cur = u128(a[i]) * o.a[j] + r[i + j] + carry;
                r[i + j] = static_cast<u64>(cur);
                carry = static_cast<u64>(cur >> 64);
            }
        }
        a = r;
        return *this;
    }

    friend constexpr i256 operator+(i256 x, const i256& y) { return x += y; }
    friend constexpr i256 operator-(i256 x, const i256& y) { return x -= y; }
    friend constexpr i256 operator*(i256 x, const i256& y) { return x *= y; }

    // As with unary minus, the unrepresentable magnitude 2^255 wraps to -2^255.
    friend constexpr i256 abs(const i256& x) { return x.negative() ? -x : x; }

    friend constexpr i256 gcd(i256 x, i256 y) {
        x = abs(x);
        y = abs(y);
        if (x == 0) return y;
        if (y == 0) return x;

        // Logical shifts also handle the magnitude of -2^255.
        auto strip_twos = [](i256& v) {
            int count = 0;
            while ((v.a[0] & 1) == 0) {
                for (int i = 0; i < 3; ++i)
                    v.a[i] = (v.a[i] >> 1) | (v.a[i + 1] << 63);
                v.a[3] >>= 1;
                ++count;
            }
            return count;
        };
        int sx = strip_twos(x), sy = strip_twos(y);
        while (x != y) {
            if (y < x) std::swap(x, y);
            y -= x;
            strip_twos(y);
        }
        for (int i = 0; i < sx && i < sy; ++i) x += x;
        return x;
    }

    friend std::istream& operator>>(std::istream& is, i256& x) {
        std::istream::sentry sentry(is);
        if (!sentry) return is;
        int c = is.peek();
        bool neg = c == '-';
        if (neg || c == '+') {
            is.get();
            c = is.peek();
        }
        if (c < '0' || c > '9') {
            is.setstate(std::ios::failbit);
            return is;
        }
        i256 value;
        bool overflow = false;
        do {
            u64 carry = c - '0';
            for (auto& limb : value.a) {
                u128 cur = u128(limb) * 10 + carry;
                limb = static_cast<u64>(cur);
                carry = static_cast<u64>(cur >> 64);
            }
            overflow |= carry != 0;
            is.get();
            c = is.peek();
        } while ('0' <= c && c <= '9');
        // Only -2^255 may have the high bit set in its unsigned magnitude.
        if (overflow || (value.negative() && !(neg && value == -value)))
            is.setstate(std::ios::failbit);
        else
            x = neg ? -value : value;
        return is;
    }

    friend std::ostream& operator<<(std::ostream& os, const i256& x) {
        i256 value = abs(x);
        char buf[80] = {}; // 78 decimal digits, sign, terminator.
        char* p = buf + sizeof(buf) - 1;
        do {
            u64 rem = 0;
            for (int i = 3; i >= 0; --i) {
                u128 cur = (u128(rem) << 64) | value.a[i];
                value.a[i] = static_cast<u64>(cur / 10);
                rem = static_cast<u64>(cur % 10);
            }
            *--p = char('0' + rem);
        } while (value != i256());
        if (x.negative()) *--p = '-';
        return os << p;
    }
};
