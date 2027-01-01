#pragma once

#include "DataStructure/Convex/SlopeTrick.hpp"

/*
reference: https://maspypy.com/slope-trick-3-slope-trick-の凸共役 
*/

template<typename T, T INF = std::numeric_limits<T>::max() / 2>
class ConjugateSlopeTrick : private SlopeTrick<T, INF> {
    using super = SlopeTrick<T, INF>;
    // Primal translations and window endpoints are integral.
    static __int128 coordinate(T x) {
        if constexpr (std::is_floating_point_v<T>) {
            assert(std::trunc(x) == x && -0x1p63L <= x && x < 0x1p63L);
        }
        return static_cast<__int128>(x);
    }
public:
    ConjugateSlopeTrick() : super() {}
    using super::is_inf;
    T f0() { return -super::top(); }
    ConjugateSlopeTrick& add_const(T a) {
        if (!super::negative_infinity) super::add_const(-a);
        return *this;
    }
    ConjugateSlopeTrick& add_x_minus_a(T c, T a = 0) {
        if (super::negative_infinity || c == 0) return *this;
        auto center = coordinate(a);
        super::add_slope(-center);
        super::sliding_window_minimum(std::min(T(0), c), std::max(T(0), c));
        super::add_slope(center);
        return *this;
    }
    ConjugateSlopeTrick& add_abs(T c, T a = 0) {
        if (super::negative_infinity) return *this;
        return add_x_minus_a(c, a).add_x_minus_a(-c, a);
    }
    ConjugateSlopeTrick& add_linear(T a, T b = 0) {
        if (!super::negative_infinity) super::shift(a).add_const(-b);
        return *this;
    }
    ConjugateSlopeTrick& shift(int a) { return super::add_slope(-static_cast<long long>(a)), *this; }
    ConjugateSlopeTrick& sliding_window_minimum(T a, T b) {
        assert(a <= b);
        if (super::negative_infinity) return *this;
        auto l = coordinate(a), r = coordinate(b);
        super::add_slope(l);
        for (auto i = l; i < r; ++i) super::add_x_minus_a(0);
        return *this;
    }
    ConjugateSlopeTrick& convolve(const std::vector<T>& g, int base = 0) {
        assert(!g.empty());
        if (super::negative_infinity) return *this;
        add_const(g[0]);
        for (int i = 1; i < int(g.size()); ++i) super::add_a_minus_x(g[i - 1] - g[i]);
        if (base != 0) shift(base);
        return *this;
    }
    ConjugateSlopeTrick& clear_left() { return super::suffix_min(), *this; }
    ConjugateSlopeTrick& clear_right() { return super::prefix_min(), *this; }
    T min_val(T p = 0) {
        return -super::eval(p);
    }
    T eval(T x = 0) {
        if (x == 0) return f0();
        if (super::negative_infinity) return INF;
        auto left = static_cast<__int128>(super::s) - super::size_l();
        auto right = static_cast<__int128>(super::s) + super::size_r();
        if (!(left <= x && x <= right)) return INF;
        __int128 i;
        if constexpr (std::is_floating_point_v<T>) i = static_cast<__int128>(std::floor(x));
        else i = static_cast<__int128>(x);
        // Check again in integer arithmetic at rounded floating-point endpoints.
        if (i < left || i > right) return INF;
        super::add_slope(-i);
        T res = f0();
        if constexpr (std::is_floating_point_v<T>) {
            T frac = x - static_cast<T>(i);
            if (frac) res += frac * super::top_r();
        }
        super::add_slope(i);
        return res;
    }
};
