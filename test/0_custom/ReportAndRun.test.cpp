#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "assumption.hpp"

#include "Graph/ReportAndRun.hpp"

template<typename T>
void check(ReportAndRun<T> &rr) {
    const int n = rr.n();
    const T inf = std::numeric_limits<T>::max();
    std::vector dis(n, std::vector<T>(n, inf));
    std::vector hops(n, std::vector<int>(n));
    for (int i = 0; i < n; ++i) dis[i][i] = 0;
    for (const auto &e : rr.edges) {
        if (e.weight >= dis[e.from][e.to]) continue;
        dis[e.from][e.to] = e.weight;
        hops[e.from][e.to] = 1;
    }
    for (int k = 0; k < n; ++k)
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                if (dis[i][k] != inf && dis[k][j] != inf) {
                    auto path = std::make_pair(dis[i][k] + dis[k][j], hops[i][k] + hops[k][j]);
                    if (path < std::make_pair(dis[i][j], hops[i][j]))
                        std::tie(dis[i][j], hops[i][j]) = path;
                }
    auto check_path = [&](int s, int t, bool found) {
        assert(rr.has_path(s, t) == found);
        auto vertices = rr.path(s, t), edges = rr.path(s, t, false);
        if (!found) {
            assert(vertices.empty() && edges.empty());
            return;
        }
        assert(vertices.size() == edges.size() + 1);
        assert(vertices.front() == s && vertices.back() == t);
        assert(int(edges.size()) == hops[s][t]);
        T cost = 0;
        for (int i = 0; i < int(edges.size()); ++i) {
            const auto &e = rr.edge(edges[i]);
            assert(e.from == vertices[i] && e.to == vertices[i + 1]);
            cost += e.weight;
        }
        assert(cost == dis[s][t]);
    };
    rr.solve();
    assert(rr.dis == dis);
    for (int s = 0; s < n; ++s)
        for (int t = 0; t < n; ++t) check_path(s, t, dis[s][t] != inf);
    std::vector<std::vector<std::pair<int, T>>> expected(n);
    for (int s = 0; s < n; ++s) {
        for (int v = 0; v < n; ++v)
            if (dis[s][v] != inf) expected[s].emplace_back(v, dis[s][v]);
        std::ranges::sort(expected[s], {}, [&](const auto &entry) {
            int v = entry.first;
            return std::tuple(dis[s][v], hops[s][v], v);
        });
    }
    for (int k = n + 1; k >= 0; --k) {
        for (auto &row : expected) if (int(row.size()) > k) row.resize(k);
        rr.solve(k);
        assert(rr.nearest == expected && rr.dis.empty() && rr.parent_edge.empty());
        for (int s = 0; s < n; ++s) {
            std::vector<bool> selected(n);
            for (auto [v, d] : expected[s]) selected[v] = true;
            for (int t = 0; t < n; ++t) check_path(s, t, selected[t]);
        }
    }
}

void test() {
    ReportAndRun<long long> empty(0), single(1);
    check(empty);
    check(single);

    // Keep original edge IDs, even after switching modes and adding a shortcut.
    ReportAndRun<int> rr(4);
    rr.add_edge(0, 1, 9);
    rr.add_edge(0, 1, 1);
    rr.add_edge(1, 2, 0);
    rr.add_edge(2, 3, 0);
    rr.solve(3);
    assert((rr.path(0, 2, false) == std::vector<int>{1, 2}));
    assert(!rr.has_path(0, 3));
    rr.solve();
    assert((rr.path(0, 3, false) == std::vector<int>{1, 2, 3}));
    rr.add_edge(0, 3, 1);
    rr.solve();
    assert(rr.parent_edge[0][3] == 4 && rr.path(0, 3, false) == std::vector<int>{4});

    // Two hubs, a zero-weight cycle, parallel edges and an isolated vertex.
    ReportAndRun<long long> hubs(13);
    for (int i = 2; i < 12; ++i) {
        hubs.add_edge(0, i, i % 2);
        hubs.add_edge(i, 1, 0);
    }
    hubs.add_edge(1, 0, 0);
    hubs.add_edge(0, 2, 3);
    hubs.add_edge(1, 1, 0);
    check(hubs);

    // Parallel edges count once. Break a weight tie by vertex id even after
    // a zero-weight prefix.
    ReportAndRun<long long> cutoff(8);
    cutoff.add_edge(7, 6, 0);
    cutoff.add_edge(6, 6, 0);
    cutoff.add_edge(6, 5, 7);
    cutoff.add_edge(6, 5, 0);
    cutoff.add_edge(6, 5, 0);
    for (int v = 4; v >= 0; --v) cutoff.add_edge(6, v, 1);
    cutoff.solve(4);
    assert((cutoff.path(7, 5, false) == std::vector<int>{0, 3}));
    assert((cutoff.path(7, 0, false) == std::vector<int>{0, 9}));
    assert(!cutoff.has_path(7, 1));
    check(cutoff);

    ReportAndRun<long long> wide(3);
    wide.add_edge(0, 1, 2000000000);
    wide.add_edge(1, 2, 2000000000);
    check(wide);

    // After the zero cycle is settled, reports can cross several vertices
    // in one round. A later report can also change just the target ID.
    auto dependencies = []<typename T>(T w) {
        ReportAndRun<T> g(13);
        for (int u = 0; u < 8; ++u) {
            g.add_edge(u, (u + 1) % 8, 0);
            g.add_edge(u, 11, w * (u + 2));
        }
        g.add_edge(0, 4, 0);
        g.add_edge(1, 10, w);
        g.add_edge(4, 9, w);
        g.add_edge(7, 8, w);
        // Cross bit_width(13) = 4 without changing any path from the cycle.
        for (int v = 0; v < 4; ++v) g.add_edge(12, v, 0);
        check(g);
        g.solve(9);
        assert((g.path(0, 9) == std::vector<int>{0, 4, 9}));
        assert((g.path(2, 9) == std::vector<int>{2, 3, 4, 9}));
        auto row = g.nearest[0];
        auto path = g.path(2, 9, false);
        g.add_edge(12, 4, 0);
        check(g);
        g.solve(9);
        assert(g.nearest[0] == row && g.path(2, 9, false) == path);
    };
    dependencies(1LL << 55);
    dependencies(0.25);
    dependencies(0.25L);

    // A detour overflows int even though every finite shortest distance fits.
    ReportAndRun<int> large(4);
    int inf = std::numeric_limits<int>::max();
    large.add_edge(0, 1, inf - 5);
    large.add_edge(1, 2, 10);
    large.add_edge(0, 2, inf - 1);
    large.solve();
    assert((large.dis[0] == std::vector<int>{0, inf - 5, inf - 1, inf}));
    for (int loops : {0, 5}) {
        for (int j = 0; j < loops; ++j) large.add_edge(0, 0, 0);
        large.solve(4);
        assert((large.nearest[0] == std::vector<std::pair<int, int>>{
            {0, 0}, {1, inf - 5}, {2, inf - 1}}));
    }

    // Fixed k must also work on inputs too large for an n-by-n table.
    const int big_n = 20000;
    ReportAndRun<int> cycle(big_n), star(big_n);
    for (int i = 0; i < big_n; ++i) {
        cycle.add_edge(i, (i + 1) % big_n, 0);
        if (i > 0) {
            star.add_edge(0, i, 0);
            star.add_edge(i, 0, 0);
        }
    }
    cycle.solve(3);
    star.solve(3);
    for (int s = 0; s < big_n; ++s) {
        assert((cycle.nearest[s] == std::vector<std::pair<int, int>>{
            {s, 0}, {(s + 1) % big_n, 0}, {(s + 2) % big_n, 0}}));
        assert((star.nearest[s] == std::vector<std::pair<int, int>>{
            {s, 0}, {s == 0 ? 1 : 0, 0}, {s <= 1 ? 2 : 1, 0}}));
        assert((cycle.path(s, (s + 2) % big_n) == std::vector<int>{s, (s + 1) % big_n, (s + 2) % big_n}));
        if (s >= 2) assert((star.path(s, 1) == std::vector<int>{s, 0, 1}));
    }

    // Many sources share a zero chain of high-outdegree vertices. Scanning
    // the outgoing edges of every settled vertex would cost Theta(k^4).
    const int k = 64, leaves = k * k;
    ReportAndRun<int> chain(leaves + k + (k - 1) * (k - 2));
    for (int s = 0; s < leaves; ++s) chain.add_edge(s, leaves, 0);
    for (int i = 0; i < k - 1; ++i) {
        chain.add_edge(leaves + i, leaves + i + 1, 0);
        for (int j = 0; j < k - 2; ++j)
            chain.add_edge(leaves + i, leaves + k + i * (k - 2) + j, 1);
    }
    chain.solve(k);
    for (int s = 0; s < leaves; ++s) {
        assert(int(chain.nearest[s].size()) == k);
        assert(chain.nearest[s].back() == std::make_pair(leaves + k - 2, 0));
        assert(!chain.has_path(s, leaves + k - 1));
    }

    // Exhaust all three-vertex loopless digraphs with each edge absent, 0 or 1.
    for (int code = 0; code < 729; ++code) {
        ReportAndRun<long long> g(3);
        int digits = code;
        for (int u = 0; u < 3; ++u)
            for (int v = 0; v < 3; ++v) if (u != v) {
                if (int digit = digits % 3) g.add_edge(u, v, digit - 1);
                digits /= 3;
            }
        check(g);
    }

    std::mt19937 rng(880301);
    for (int t = 0; t < 500; ++t) {
        int n = 1 + rng() % 12, m = rng() % (4 * n + 1);
        ReportAndRun<long long> g(n);
        for (int i = 0; i < m; ++i) {
            int u = rng() % n, v = rng() % n, w = rng() % 4;
            g.add_edge(u, v, w);
        }
        check(g);
    }
}

int main() {
    test();
    int a, b;
    std::cin >> a >> b;
    std::cout << a + b << '\n';
}
