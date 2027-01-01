#pragma once

#include "DataStructure/Treap.hpp"

template<typename T = long long, typename Sum = __int128,
         template<typename> class Allocator = DefaultAllocator, bool persistent = false>
class GeneralSlopeTrick {
    static_assert(std::numeric_limits<T>::is_signed && std::numeric_limits<T>::is_integer);
    static_assert(std::numeric_limits<Sum>::is_signed && std::numeric_limits<Sum>::is_integer);

    // A monotone path in (x, p), where p is a subgradient. Area is measured
    // relative to the initial slope. Persistent Treap merges use the node count.
    struct Value {
        T dx = 0, dp = 0;
        Sum area = 0;
        int cnt = 0;
        int size() const { return cnt; }
        Value operator+(const Value &v) const {
            return {T(dx + v.dx), T(dp + v.dp), area + v.area + Sum(dp) * v.dx, cnt + v.cnt};
        }
    };
    using Tree = Treap<void, Value, void, false, Allocator, persistent, true>;
    Tree tree;
    T x = 0, p = 0;
    Sum y = 0; // f(x) at the start of the finite path
    bool dual = false, bounded_l = false, bounded_r = false;
    enum class State { normal, positive_inf, negative_inf };
    State state = State::normal;

    T width(const Value &v) const { return dual ? v.dp : v.dx; }
    T height(const Value &v) const { return dual ? v.dx : v.dp; }
    Sum area(const Value &v) const { return dual ? Sum(v.dx) * v.dp - v.area : v.area; }
    Value step(T dx, T dp) const {
        return dual ? Value{dp, dx, 0, 1} : Value{dx, dp, 0, 1};
    }
    T last_x() const { return x + width(tree.product()); }
    T last_p() const { return p + height(tree.product()); }
    bool unbounded(T slope) const {
        return (!bounded_l && slope < p) || (!bounded_r && slope > last_p());
    }
    GeneralSlopeTrick& set_infinite(State s) {
        *this = GeneralSlopeTrick();
        state = s;
        return *this;
    }
    // Cut at a, leaving the right part in tree. Extract any vertical step
    // at a separately, so repeated updates at one coordinate coalesce.
    std::pair<Tree, T> cut(T a) {
        bool affine = tree.empty() && !bounded_l && !bounded_r;
        if (a < x || affine) {
            if (!affine) tree.push_front(step(x - a, 0));
            y += Sum(p) * (Sum(a) - x);
            x = a;
            return {Tree(), 0};
        }
        T r = last_x();
        if (r < a) {
            tree.push_back(step(a - r, 0));
            return {std::move(tree), 0};
        }
        auto left = tree.split_value([&](const Value &v) { return width(v) < a - x; });
        T need = a - x - width(left.product());
        if (need > 0) {
            auto mid = tree.split_size(1);
            T len = width(mid.product());
            assert(need <= len);
            if (need < len) {
                left.push_back(step(need, 0));
                tree.push_front(step(len - need, 0));
                return {std::move(left), 0};
            }
            left.right_merge(mid);
        }
        auto mid = tree.split_value([&](const Value &v) { return width(v) == 0; });
        T jump = height(mid.product());
        return {std::move(left), jump};
    }
    // Add a two-piece function with slopes l and r, zero at a.
    GeneralSlopeTrick& add_hinge(T a, T l, T r) {
        assert(l <= r);
        if (state != State::normal || l == r) return *this;
        if (bounded_l && a <= x) return add_linear(r, -Sum(r) * a);
        if (bounded_r && a >= last_x()) return add_linear(l, -Sum(l) * a);
        auto [left, jump] = cut(a);
        left.push_back(step(0, jump + (r - l)));
        tree.left_merge(left);
        return add_linear(l, -Sum(l) * a);
    }
    GeneralSlopeTrick& restrict_at(T a, bool keep_left) {
        if (empty()) return *this;
        T r = last_x();
        if (keep_left ? bounded_r && a >= r : bounded_l && a <= x) return *this;
        if (keep_left ? bounded_l && a < x : bounded_r && a > r)
            return set_infinite(State::positive_inf);
        auto [left, jump] = cut(a);
        if (keep_left) {
            bounded_r = true;
            tree.swap(left);
        }
        else {
            Value v = left.product();
            y += Sum(p) * width(v) + area(v);
            x = a;
            p += height(v) + jump;
            bounded_l = true;
        }
        return *this;
    }

public:
    static constexpr T X_INF = std::numeric_limits<T>::max() / 2;
    static constexpr Sum INF = std::numeric_limits<Sum>::max() / 2;

    GeneralSlopeTrick() = default;
    static GeneralSlopeTrick point(T a = 0, Sum value = 0) {
        GeneralSlopeTrick f;
        f.x = a;
        f.y = value;
        f.bounded_l = f.bounded_r = true;
        return f;
    }
    static GeneralSlopeTrick interval(T l, T r, Sum value = 0) {
        auto f = point(l, value);
        if (l > r) f.state = State::positive_inf;
        if (l < r) f.tree.push_back(f.step(r - l, 0));
        return f;
    }
    bool empty() const { return state == State::positive_inf; }
    std::pair<T, T> domain() const {
        if (empty()) return {X_INF, -X_INF};
        return {bounded_l ? x : -X_INF, bounded_r ? last_x() : X_INF};
    }
    Sum eval(T a = 0) const {
        if (empty() || (bounded_l && a < x) || (bounded_r && a > last_x())) return INF;
        if (state == State::negative_inf) return -INF;
        Value v = tree.prefix_product_cond([&](const Value &v) { return x + width(v) <= a; });
        Sum d = Sum(a) - x;
        return y + d * p + area(v) + (d - width(v)) * height(v);
    }
    // Minimum of f(x) - slope * x. The optimum is at the crossing of p = slope.
    Sum min_val(T slope = 0) const {
        if (empty()) return INF;
        if (state == State::negative_inf || unbounded(slope)) return -INF;
        Value v = tree.prefix_product_cond([&](const Value &v) { return p + height(v) < slope; });
        return y + area(v) + Sum(p) * width(v) - Sum(slope) * (x + width(v));
    }
    Sum top() const { return min_val(); }
    std::pair<T, T> top_interval(T slope = 0) const {
        if (state != State::normal || unbounded(slope)) return {X_INF, -X_INF};
        Value l = tree.prefix_product_cond([&](const Value &v) { return p + height(v) < slope; });
        Value r = tree.prefix_product_cond([&](const Value &v) { return p + height(v) <= slope; });
        return {!bounded_l && slope == p ? -X_INF : x + width(l),
                !bounded_r && slope == last_p() ? X_INF : x + width(r)};
    }

    GeneralSlopeTrick& add_const(Sum b) {
        if (state == State::normal) y += b;
        return *this;
    }
    GeneralSlopeTrick& add_linear(T a, Sum b = 0) {
        if (state == State::normal) {
            p += a;
            y += Sum(a) * x + b;
        }
        return *this;
    }
    GeneralSlopeTrick& shift(T a) {
        if (!empty()) x += a;
        return *this;
    }
    GeneralSlopeTrick& add_x_minus_a(T a, T w = 1) { return add_hinge(a, 0, w); }
    GeneralSlopeTrick& add_a_minus_x(T a, T w = 1) { return add_hinge(a, -w, 0); }
    GeneralSlopeTrick& add_abs(T a, T w = 1) { return add_hinge(a, -w, w); }
    GeneralSlopeTrick& conjugate() {
        if (empty()) return set_infinite(State::negative_inf);
        if (state == State::negative_inf) return set_infinite(State::positive_inf);
        y = Sum(x) * p - y;
        std::swap(x, p);
        dual = !dual;
        bounded_l = !bounded_l;
        bounded_r = !bounded_r;
        return *this;
    }
    GeneralSlopeTrick& restrict_left(T l) { return restrict_at(l, false); }
    GeneralSlopeTrick& restrict_right(T r) { return restrict_at(r, true); }
    GeneralSlopeTrick& restrict_domain(T l, T r) { return restrict_left(l).restrict_right(r); }

    // Add the smaller path as an affine function plus its slope jumps.
    GeneralSlopeTrick& operator+=(GeneralSlopeTrick g) {
        if (empty() || g.empty()) return set_infinite(State::positive_inf);
        if (g.state == State::negative_inf || (state == State::normal && tree.size() < g.tree.size()))
            std::swap(*this, g);
        if (g.bounded_l) restrict_left(g.x);
        if (g.bounded_r) restrict_right(g.last_x());
        if (state != State::normal) return *this;
        add_linear(g.p, g.y - Sum(g.p) * g.x);
        T a = g.x;
        for (int i = 0; i < g.tree.size(); ++i) {
            const Value &v = g.tree.kth(i)->org;
            a += g.width(v);
            if (T w = g.height(v)) add_x_minus_a(a, w);
        }
        return *this;
    }
    GeneralSlopeTrick& convolve(GeneralSlopeTrick g) {
        if (empty() || g.empty()) return set_infinite(State::positive_inf);
        if (state == State::negative_inf || g.state == State::negative_inf) {
            // The value is -infinity on the sum of the two domains.
            bool lo = bounded_l && g.bounded_l, hi = bounded_r && g.bounded_r;
            T l = lo ? x + g.x : 0, r = hi ? last_x() + g.last_x() : 0;
            set_infinite(State::negative_inf);
            if (lo) restrict_left(l);
            if (hi) restrict_right(r);
            return *this;
        }
        g.conjugate();
        conjugate() += std::move(g);
        return conjugate();
    }
    GeneralSlopeTrick& sliding_window_minimum(T a, T b) {
        assert(a <= b);
        return a == b ? shift(a) : convolve(interval(a, b));
    }
    GeneralSlopeTrick& prefix_min() { return convolve(GeneralSlopeTrick().restrict_left(0)); }
    GeneralSlopeTrick& suffix_min() { return convolve(GeneralSlopeTrick().restrict_right(0)); }
};
