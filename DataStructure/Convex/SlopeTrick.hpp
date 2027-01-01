#pragma once

/*
reference: https://maspypy.com/slope-trick-1-解説編
*/

template<typename T, T INF = std::numeric_limits<T>::max() / 2>
class SlopeTrick {
    using min_heap = std::priority_queue<T, std::vector<T>, std::greater<T>>;
    using max_heap = std::priority_queue<T>;
    max_heap pq_l;
    min_heap pq_r;
    // h(x) = c + s*x + left and right hinges. Positive s implies L is empty,
    // negative s implies R is empty. Only finite breakpoints enter the heaps.
    T c{};
protected:
    long long s = 0;
    bool negative_infinity = false;
    T top_l() const { return pq_l.empty() ? -INF : pq_l.top() + add_l; }
    T top_r() const { return pq_r.empty() ? INF : pq_r.top() + add_r; }
    T pop_l() { assert(!pq_l.empty()); T res = top_l(); pq_l.pop(); return res; }
    T pop_r() { assert(!pq_r.empty()); T res = top_r(); pq_r.pop(); return res; }
    void push_l(T a) { if (pq_l.empty()) add_l = 0; pq_l.push(a - add_l); }
    void push_r(T a) { if (pq_r.empty()) add_r = 0; pq_r.push(a - add_r); }
    T add_l{}, add_r{};

    // Normalize the residual slope, moving only actual breakpoints.
    void add_slope(__int128 delta) {
        if (negative_infinity) return;
        delta += s;
        while (delta > 0 && !pq_l.empty()) {
            T x = pop_l();
            c += x;
            push_r(x);
            --delta;
        }
        while (delta < 0 && !pq_r.empty()) {
            T x = pop_r();
            c -= x;
            push_l(x);
            ++delta;
        }
        assert(LLONG_MIN <= delta && delta <= LLONG_MAX);
        s = static_cast<long long>(delta);
    }
public:
    SlopeTrick() = default;
    bool is_inf(T v) { return v >= INF || v <= -INF; }
    int size_l() { return pq_l.size(); }
    int size_r() { return pq_r.size(); }
    int size() { return size_l() + size_r(); }
    T top() { return s || negative_infinity ? -INF : c; }
    std::pair<T, T> top_interval() {
        if (s || negative_infinity) return {INF, -INF};
        return {top_l(), top_r()};
    }
    SlopeTrick& add_const(T a) { if (!negative_infinity) c += a; return *this; }
    SlopeTrick& add_x_minus_a(T a) {
        if (negative_infinity) return *this;
        if (s < 0) {
            ++s;
            c -= a;
            push_l(a);
            return *this;
        }
        if (!pq_l.empty() && top_l() > a) c += top_l() - a;
        push_l(a), push_r(pop_l());
        return *this;
    }
    SlopeTrick& add_a_minus_x(T a) {
        if (negative_infinity) return *this;
        if (s > 0) {
            --s;
            c += a;
            push_r(a);
            return *this;
        }
        if (!pq_r.empty() && top_r() < a) c += a - top_r();
        push_r(a), push_l(pop_r());
        return *this;
    }
    SlopeTrick& add_abs(T a) { return add_x_minus_a(a).add_a_minus_x(a); } 
    SlopeTrick& add_linear(int a, T b) {
        add_const(b);
        add_slope(a);
        return *this;
    }
    SlopeTrick& shift(T a) {
        if (negative_infinity) return *this;
        c -= s * a;
        if (!pq_l.empty()) add_l += a;
        if (!pq_r.empty()) add_r += a;
        return *this;
    }
    SlopeTrick& sliding_window_minimum(T a, T b) {
        assert(a <= b);
        if (negative_infinity) return *this;
        if (s > 0) return shift(b);
        if (s < 0) return shift(a);
        if (!pq_l.empty()) add_l += a;
        if (!pq_r.empty()) add_r += b;
        return *this;
    }
    SlopeTrick& prefix_min() {
        if (s > 0) negative_infinity = true;
        min_heap().swap(pq_r);
        return *this;
    }
    SlopeTrick& suffix_min() {
        if (s < 0) negative_infinity = true;
        max_heap().swap(pq_l);
        return *this;
    }
    T eval(T x) {
        if (negative_infinity) return -INF;
        T res = c + s * x;
        auto tl = pq_l; auto tr = pq_r;
        for (; !tl.empty(); tl.pop()) res += std::max(T(0), (tl.top() + add_l) - x);
        for (; !tr.empty(); tr.pop()) res += std::max(T(0), x - (tr.top() + add_r));
        return res;
    }
};
