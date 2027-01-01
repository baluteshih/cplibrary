#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "assumption.hpp"
#include "DataStructure/Convex/GeneralSlopeTrick.hpp"

using ll = long long;
using Costs = std::map<ll, ll>;

int allocated = 0, live = 0;
template<typename Node>
struct CountingAllocator {
    static Node* allocate(auto&&... args) {
        ++allocated;
        ++live;
        return new Node(std::forward<decltype(args)>(args)...);
    }
    static void deallocate(Node *p) {
        --live;
        delete p;
    }
};

template<class F>
void check(const F &f, const Costs &cost) {
    int before = allocated;
    assert(f.empty() == cost.empty());
    if (cost.empty()) {
        assert(f.eval(0) == F::INF && f.top() == F::INF);
        assert(f.domain() == std::pair(F::X_INF, -F::X_INF));
        assert(f.top_interval() == f.domain());
    }
    else {
        ll l = cost.begin()->first, r = cost.rbegin()->first;
        assert(f.domain() == std::pair(l, r));
        assert(f.eval(l - 1) == F::INF && f.eval(r + 1) == F::INF);
        for (auto [x, y] : cost) assert(f.eval(x) == y);
        for (ll p : {-7, -1, 0, 1, 5}) {
            ll best = LLONG_MAX, a = l, b = l;
            for (auto [x, y] : cost) {
                if (y - p * x < best) best = y - p * x, a = x;
                if (y - p * x == best) b = x;
            }
            assert(f.min_val(p) == best && f.top_interval(p) == std::pair(a, b));
        }
    }
    assert(allocated == before);
}

template<bool persistent>
void branches() {
    using F = GeneralSlopeTrick<ll, __int128, CountingAllocator, persistent>;
    std::mt19937 rng(880301);
    std::vector<std::pair<F, Costs>> versions;
    Costs init;
    for (ll x = -9; x <= 9; ++x) init[x] = 0;
    versions.emplace_back(F::interval(-9, 9), init);
    for (int i = 1; i <= 1500; ++i) {
        int j = rng() % i, k = rng() % i, before = allocated;
        auto [f, cost] = versions[j];
        if constexpr (persistent) assert(allocated == before);
        const auto &[g, other] = versions[k];
        ll a = int(rng() % 15) - 7, w = rng() % 6;
        Costs next;
        auto relax = [&](ll x, ll y) {
            auto [it, inserted] = next.emplace(x, y);
            if (!inserted) it->second = std::min(it->second, y);
        };
        switch (rng() % 12) {
        case 0:
            f.add_abs(a, w);
            for (auto &[x, y] : cost) y += w * std::abs(x - a);
            break;
        case 1:
            f.add_x_minus_a(a, w);
            for (auto &[x, y] : cost) y += w * std::max(0LL, x - a);
            break;
        case 2:
            f.add_a_minus_x(a, w);
            for (auto &[x, y] : cost) y += w * std::max(0LL, a - x);
            break;
        case 3:
            f.add_linear(a, w).add_const(-2);
            for (auto &[x, y] : cost) y += a * x + w - 2;
            break;
        case 4:
            f.shift(a);
            for (auto [x, y] : cost) next[x + a] = y;
            cost.swap(next);
            break;
        case 5:
            f.sliding_window_minimum(a, a + w);
            for (auto [x, y] : cost)
                for (ll t = a; t <= a + w; ++t) relax(x + t, y);
            cost.swap(next);
            break;
        case 6:
            f.restrict_domain(a, a + w);
            cost.erase(cost.begin(), cost.lower_bound(a));
            cost.erase(cost.upper_bound(a + w), cost.end());
            break;
        case 7:
            f.prefix_min().restrict_right(10);
            for (auto [x, y] : cost)
                for (ll t = x; t <= 10; ++t) relax(t, y);
            cost.swap(next);
            break;
        case 8:
            f.suffix_min().restrict_left(-10);
            for (auto [x, y] : cost)
                for (ll t = x; t >= -10; --t) relax(t, y);
            cost.swap(next);
            break;
        case 9:
            f.conjugate();
            for (ll p = -8; p <= 8; ++p) assert(f.eval(p) == -versions[j].first.min_val(p));
            f.add_x_minus_a(a, w).conjugate();
            for (auto [x, y] : cost)
                for (ll t = 0; t <= w; ++t) relax(x + t, y + a * t);
            cost.swap(next);
            break;
        case 10:
            f += g;
            for (auto [x, y] : cost)
                if (other.contains(x)) next[x] = y + other.at(x);
            cost.swap(next);
            break;
        case 11:
            f.convolve(g);
            for (auto [x, y] : cost)
                for (auto [t, v] : other) relax(x + t, y + v);
            cost.swap(next);
            break;
        }
        check(f, cost);
        check(versions[j].first, versions[j].second);
        check(g, other);
        versions.emplace_back(std::move(f), std::move(cost));
    }
    for (const auto &[f, cost] : versions) check(f, cost);
}

template<class F>
void edges() {
    constexpr ll I = F::X_INF;
    F f;
    f.add_linear(2, 3);
    assert(f.top() == -F::INF && f.eval(-4) == -5);
    assert(f.top_interval() == std::pair(I, -I));
    assert(f.top_interval(2) == std::pair(-I, I));
    auto g = f;
    f.add_a_minus_x(4, 2);
    assert(f.top() == 11 && f.top_interval() == std::pair(-I, 4LL));
    g.prefix_min().restrict_domain(-3, 4).shift(1);
    assert(g.eval(0) == -F::INF && g.eval(6) == F::INF);
    g.convolve(F::interval(1, 2));
    assert(g.domain() == std::pair(-1LL, 7LL) && g.eval(7) == -F::INF);
    g += F::interval(4, 8);
    assert(g.domain() == std::pair(4LL, 7LL) && g.top() == -F::INF);
    g.conjugate();
    assert(g.empty());
    g.conjugate();
    assert(g.domain() == std::pair(-I, I) && g.eval(0) == -F::INF);

    g = F::point();
    g.shift(-1).add_abs(0, 3).shift(1);
    assert(g.eval(0) == 3);
    g = F::point();
    g.shift(3).add_abs(0, 1000000000);
    for (int i = 0; i < 3; ++i) g.sliding_window_minimum(-1, 0);
    assert(g.eval(0) == 3000000000LL);
    f = F();
    for (int i = 0; i < 10000; ++i) f.add_abs(0, 1000000000);
    assert(f.eval(1000000000) == __int128(10000000000000LL) * 1000000000);
    f += f;
    assert(f.eval(-1) == 20000000000000LL);
    f.convolve(f);
    assert(f.eval(-1) == 20000000000000LL);
}

int main() {
    edges<GeneralSlopeTrick<>>();
    edges<GeneralSlopeTrick<ll, __int128, DefaultAllocator, true>>();
    branches<false>();
    assert(live == 0);
    branches<true>();
    assert(live == 0);
    int a, b;
    if (std::cin >> a >> b) std::cout << a + b << '\n';
}
