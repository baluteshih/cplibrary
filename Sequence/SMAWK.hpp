#pragma once

// Supports both:
// - f(r, c): value function, compared by comp (default std::less<> -> leftmost min)
// - select(r, u, v): for u < v, returns true iff v is strictly better than u in row r
// Required: for all r0 < r1, u < v: select(r0, u, v) => select(r1, u, v)
template<typename F, typename Compare = std::less<>>
std::vector<int> SMAWK(int n, int m, F &&f, Compare comp = Compare()) {
    assert(n >= 0 && m >= 0);
    if (n == 0) return {};
    assert(m > 0);
    auto select = [&](int r, int u, int v) -> bool {
        if constexpr (std::invocable<F&, int, int, int>) return f(r, u, v);
        else return comp(f(r, v), f(r, u));
    };
    auto solve = [&](auto &&self, int r0, int step, int rn, const std::vector<int> &c) -> std::vector<int> {
        std::vector<int> c2;
        c2.reserve(std::min<int>(rn, c.size()));
        for (int i : c) {
            while (!c2.empty() && select(r0 + int(c2.size() - 1) * step, c2.back(), i)) c2.pop_back();
            if (int(c2.size()) < rn) c2.push_back(i);
        }
        if (rn == 1) return {c2[0]};
        auto a2 = self(self, r0 + step, step * 2, rn / 2, c2);
        std::vector<int> ans(rn);
        for (int i = 0; i < int(a2.size()); ++i) ans[i * 2 + 1] = a2[i];
        for (int i = 0, j = 0; i < rn; i += 2) {
            ans[i] = c2[j];
            const int end = i + 1 == rn ? c2.back() : ans[i + 1];
            assert(c2[j] <= end);
            while (c2[j] < end)
                if (select(r0 + i * step, ans[i], c2[++j])) ans[i] = c2[j];
        }
        return ans;
    };
    std::vector<int> col(m);
    std::iota(col.begin(), col.end(), 0);
    return solve(solve, 0, 1, n, col);
}
