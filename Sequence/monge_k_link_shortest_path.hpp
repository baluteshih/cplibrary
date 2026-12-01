#pragma once

// source: Chi & Lian (2026), "A deterministic O(n log n) algorithm for fixed-link shortest paths in concave Monge graphs" (Theorem 1.2)

#include "Sequence/SMAWK.hpp"
#include "Sequence/LARSCH.hpp"

// Lemma 3.4: Given shortest paths a (p edges) and b (q edges) with the same endpoints in G_c,
// constructs a shortest path in G_c with exactly r edges (p <= r <= q) in O(q) time.
inline std::vector<int> monge_path_exchange(const std::vector<int> &a, const std::vector<int> &b, int r) {
    int p = int(a.size()) - 1, q = int(b.size()) - 1;
    assert(p <= r && r <= q);
    if (r == p) return a;
    if (r == q) return b;
    for (int j = 0, i = 0, target = r - p; j < q; ++j) {
        while (i < p && a[i + 1] <= b[j]) ++i;
        if (j - i == target && b[j + 1] < a[i + 1]) {
            std::vector<int> res;
            res.reserve(r + 1);
            res.insert(res.end(), b.begin(), b.begin() + j + 1);
            res.insert(res.end(), a.begin() + i + 1, a.end());
            return res;
        }
    }
    assert(false);
    return {};
}

// Theorem 1.2: O(n log(min(k - 1, n - k) + 2)) time, O(n) space.
// w(i, j) (0 <= i < j <= n, |w| <= W): concave Monge if minimize=true, convex Monge if minimize=false.
template<
    bool minimize = true,
    typename SumT = void,  // 2 * n * W (defaults to decltype(w(0, 1)))
    typename CalcT = void, // 3 * n^2 * W (defaults to SumT)
    typename WFn
>
auto monge_k_link_shortest_path(int n, int k, WFn &&w) {
    using RawT = std::decay_t<std::invoke_result_t<WFn&, int, int>>;
    using ST = std::conditional_t<std::is_void_v<SumT>, RawT, SumT>;
    using CT = std::conditional_t<std::is_void_v<CalcT>, ST, CalcT>;
    assert(n >= 1 && 1 <= k && k <= n);

    auto weight = [&](int a, int b) -> ST { return minimize ? ST(w(a, b)) : -ST(w(a, b)); };
    auto path_weight = [&](const std::vector<int> &p) -> ST {
        ST s = ST(0);
        for (int i = 0; i + 1 < int(p.size()); ++i) s += weight(p[i], p[i + 1]);
        return s;
    };
    auto finish = [&](ST cost, std::vector<int> p) -> std::pair<ST, std::vector<int>> {
        return {minimize ? cost : -cost, std::move(p)};
    };

    if (k == 1) return finish(weight(0, n), {0, n});
    if (k == n) {
        std::vector<int> all(n + 1);
        std::iota(all.begin(), all.end(), 0);
        ST total = path_weight(all);
        return finish(total, std::move(all));
    }

    auto extreme_path = [&](int u, int t, ST charge, auto cmp) -> std::vector<int> {
        int m = t - u;
        std::vector<CT> dp(m + 1, CT(0));
        std::vector<int> pre(m + 1, -1), path;
        LARSCH solver(m, [&](int i, int j) -> CT {
            return dp[j] + CT(weight(u + j, u + i)) + CT(charge);
        }, cmp);
        for (int i = 1; i <= m; ++i) {
            int j = solver.query(i);
            pre[i] = j;
            dp[i] = dp[j] + CT(weight(u + j, u + i)) + CT(charge);
        }
        for (int x = m; x != -1; x = pre[x]) path.push_back(u + x);
        std::reverse(path.begin(), path.end());
        return path;
    };

    auto one_edge_update = [&](const std::vector<int> &path, int delta) -> std::pair<ST, std::vector<int>> {
        int r = int(path.size()) - 1, u = path[0], t = path[r], nr = r + delta;
        assert(1 <= nr && nr <= t - u);
        std::vector<std::vector<int>> lv(nr + 1), lp(nr + 1);
        lv[0] = {u};
        std::vector<ST> cur_d = {ST(0)};
        for (int lay = 1; lay <= nr; ++lay) {
            const auto &X = lv[lay - 1];
            int yl = (lay == nr ? t : delta == 1 ? std::max(path[lay - 1], u + 1) : path[lay]);
            int yr = (lay == nr ? t : delta == 1 ? std::min(path[lay], t - 1) : path[lay + 1]);
            int xn = int(X.size()), y_off = 0;
            auto &V = lv[lay], &P = lp[lay];
            std::vector<ST> nd;
            V.reserve(yr - yl + 1), P.reserve(yr - yl + 1), nd.reserve(yr - yl + 1);
            if (X.back() == yl) {
                if (xn >= 2) {
                    int bc = 0;
                    ST bv = cur_d[0] + weight(X[0], yl);
                    for (int col = 1; col < xn - 1; ++col)
                        if (ST v = cur_d[col] + weight(X[col], yl); v < bv) bv = v, bc = col;
                    V.push_back(yl), P.push_back(bc), nd.push_back(bv);
                }
                y_off = 1;
            }
            if (int rem = yr - yl + 1 - y_off; rem > 0) {
                auto arg = SMAWK(rem, xn, [&](int row, int col) -> ST {
                    return cur_d[col] + weight(X[col], yl + y_off + row);
                });
                for (int row = 0; row < rem; ++row) {
                    int y = yl + y_off + row, col = arg[row];
                    V.push_back(y), P.push_back(col), nd.push_back(cur_d[col] + weight(X[col], y));
                }
            }
            cur_d.swap(nd);
        }
        std::vector<int> res(nr + 1);
        for (int lay = nr, idx = 0; lay >= 0; --lay) {
            res[lay] = lv[lay][idx];
            if (lay > 0) idx = lp[lay][idx];
        }
        return {cur_d[0], std::move(res)};
    };

    auto adjust = [&](const std::vector<int> &bounds, std::vector<std::vector<int>> &ps,
                      int delta, int steps) -> std::pair<ST, ST> {
        int b = int(bounds.size()) - 1;
        std::vector<std::vector<int>> cand_p(b);
        std::vector<ST> cur_w(b), cand_w(b);
        using Entry = std::pair<ST, int>;
        std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> pq;
        auto enqueue = [&](int id) {
            int len = bounds[id + 1] - bounds[id], r = int(ps[id].size()) - 1;
            if ((delta == 1 && r < len) || (delta == -1 && r > 1)) {
                auto [nw, np] = one_edge_update(ps[id], delta);
                cand_w[id] = nw, cand_p[id] = std::move(np);
                pq.emplace(nw - cur_w[id], id);
            }
        };
        for (int id = 0; id < b; ++id) cur_w[id] = path_weight(ps[id]), enqueue(id);
        ST last_diff = ST(0);
        for (int step = 0; step < steps; ++step) {
            auto [diff, id] = pq.top();
            pq.pop();
            ps[id].swap(cand_p[id]), cur_w[id] = cand_w[id], last_diff = diff;
            if (step + 1 < steps) enqueue(id);
        }
        return {delta == 1 ? -last_diff : last_diff, cur_w[0]};
    };

    int B = std::min(k, n - k + 1);
    std::vector<int> bounds(B + 1);
    for (int i = 0; i <= B; ++i) bounds[i] = int(1LL * i * n / B);
    bool c_is_inf = (B == k);
    ST charge = ST(0);
    if (!c_is_inf) {
        std::vector<std::vector<int>> init_p(B);
        for (int id = 0; id < B; ++id) {
            init_p[id].resize(bounds[id + 1] - bounds[id] + 1);
            std::iota(init_p[id].begin(), init_p[id].end(), bounds[id]);
        }
        charge = adjust(bounds, init_p, -1, B - 1).first;
    }

    while (int(bounds.size()) - 1 > 1) {
        std::vector<int> nb;
        for (int i = 0; i < int(bounds.size()) - 1; i += 2) nb.push_back(bounds[i]);
        nb.push_back(n);
        bounds.swap(nb);

        int b = int(bounds.size()) - 1, L = 0, U = 0;
        std::vector<std::vector<int>> p_min(b), p_max(b);
        if (c_is_inf) {
            for (int id = 0; id < b; ++id) p_max[id] = {bounds[id], bounds[id + 1]};
            L = U = b, c_is_inf = false;
        } else {
            for (int id = 0; id < b; ++id) {
                p_min[id] = extreme_path(bounds[id], bounds[id + 1], charge, std::less<>());
                p_max[id] = extreme_path(bounds[id], bounds[id + 1], charge, std::less_equal<>());
                L += int(p_min[id].size()) - 1, U += int(p_max[id].size()) - 1;
            }
        }
        if (L <= k && k <= U) {
            if (b == 1) {
                auto ans_p = monge_path_exchange(p_min[0], p_max[0], k);
                ST total = path_weight(ans_p);
                return finish(total, std::move(ans_p));
            }
        } else {
            bool add = (U < k);
            auto &ps = add ? p_max : p_min;
            auto [nc, w0] = adjust(bounds, ps, add ? 1 : -1, add ? k - U : L - k);
            charge = nc;
            if (b == 1) return finish(w0, std::move(ps[0]));
        }
    }
    assert(false);
    return finish(ST(0), {});
}
