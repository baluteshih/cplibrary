#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "assumption.hpp"

#include "Sequence/MonotoneConcave1D1D.hpp"

struct SimpleSeg {
    int n;
    std::vector<long long> mx;
    SimpleSeg(const std::vector<long long> &a) : n(a.size()), mx(4 * n) {
        auto build = [&](auto &&self, int rt, int l, int r) -> void {
            if (r - l == 1) { mx[rt] = a[l]; return; }
            int mid = (l + r) >> 1;
            self(self, rt << 1, l, mid);
            self(self, rt << 1 | 1, mid, r);
            mx[rt] = std::max(mx[rt << 1], mx[rt << 1 | 1]);
        };
        build(build, 1, 0, n);
    }
    int range_left_search(const auto &cond, int L, int R) {
        auto dfs = [&](auto &&self, int rt, int l, int r) -> int {
            if (r <= L || R <= l || !cond(mx[rt])) return R;
            if (r - l == 1) return l;
            int mid = (l + r) >> 1;
            int res = self(self, rt << 1, l, mid);
            return res == R ? self(self, rt << 1 | 1, mid, r) : res;
        };
        return dfs(dfs, 1, 0, n);
    }
};

struct OnlyLess {
    long long v;
    bool operator<(const OnlyLess &o) const { return v < o.v; }
};

void test() {
    std::mt19937_64 rng(880301);

    // 1. Edge cases & OnlyLess
    {
        MonotoneConcave1D1D s0(0, [](int, int) { return 0; });
        (void)s0;
        MonotoneConcave1D1D s1(1, [](int, int) { return OnlyLess{0}; });
        assert(s1.query(1) == 0);
        MonotoneConcave1D1D s1_r0(1, [](int, int) { return OnlyLess{0}; }, std::less<>(), 0);
        assert(s1_r0.query(0) == 0);
    }

    // 2. Random concave Monge (min) & convex Monge (max), 2-arg, 3-arg, r0 = 0, r0 = k
    for (int n : {1, 2, 3, 4, 5, 8, 15, 16, 33, 80}) {
        for (int tc = 0; tc < 10; ++tc) {
            std::vector<std::vector<long long>> W(n + 1, std::vector<long long>(n + 1, 0));
            for (int i = 0; i <= n; ++i) W[0][i] = int(rng() % 21) - 10;
            for (int j = 0; j <= n; ++j) W[j][0] = int(rng() % 21) - 10;
            for (int j = 1; j <= n; ++j)
                for (int i = 1; i <= n; ++i) {
                    long long d = int(rng() % 5); // cross-diff >= 0 => concave Monge
                    W[j][i] = W[j][i - 1] + W[j - 1][i] - W[j - 1][i - 1] + d;
                }

            std::vector<long long> extra(n + 1);
            for (int i = 0; i <= n; ++i) extra[i] = int(rng() % 11) - 5;

            // 2a. 2-arg concave min DP
            std::vector<long long> dp(n + 1, 0), brute(n + 1, 0);
            dp[0] = brute[0] = extra[0];
            MonotoneConcave1D1D solver_min(n, [&](int i, int j) {
                assert(0 <= j && j < i && i <= n);
                return dp[j] + W[j][i];
            });
            for (int i = 1; i <= n; ++i) {
                int got = solver_min.query(i);
                int best = 0;
                for (int j = 1; j < i; ++j)
                    if (brute[j] + W[j][i] < brute[best] + W[best][i]) best = j;
                assert(got == best);
                dp[i] = dp[got] + W[got][i] + extra[i];
                brute[i] = brute[best] + W[best][i] + extra[i];
            }

            // 2b. 2-arg convex max DP with std::greater<>()
            std::fill(dp.begin(), dp.end(), 0);
            std::fill(brute.begin(), brute.end(), 0);
            dp[0] = brute[0] = extra[0];
            MonotoneConcave1D1D solver_max(n, [&](int i, int j) {
                assert(0 <= j && j < i && i <= n);
                return dp[j] - W[j][i];
            }, std::greater<>());
            for (int i = 1; i <= n; ++i) {
                int got = solver_max.query(i);
                int best = 0;
                for (int j = 1; j < i; ++j)
                    if (brute[j] - W[j][i] > brute[best] - W[best][i]) best = j;
                assert(got == best);
                dp[i] = dp[got] - W[got][i] + extra[i];
                brute[i] = brute[best] - W[best][i] + extra[i];
            }

            // 2c. 3-arg select with r0 = 0
            MonotoneConcave1D1D solver_sel(n, [&](int i, int u, int v) {
                assert(0 <= u && u < v && v <= i && i < n);
                return W[v][i] < W[u][i];
            }, std::less<>(), 0);
            for (int i = 0; i < n; ++i) {
                int got = solver_sel.query(i);
                int best = 0;
                for (int j = 1; j <= i; ++j)
                    if (W[j][i] < W[best][i]) best = j;
                assert(got == best);
            }

            // 2d. Delayed transition r0 = k
            if (n >= 3) {
                int k = int(rng() % (n - 1)) + 2;
                std::fill(dp.begin(), dp.end(), 0);
                std::fill(brute.begin(), brute.end(), 0);
                for (int i = 0; i < k; ++i) dp[i] = brute[i] = extra[i];
                MonotoneConcave1D1D solver_del(n - k + 1, [&](int i, int j) {
                    return dp[j] + W[j][i];
                }, std::less<>(), k);
                for (int i = k; i <= n; ++i) {
                    int got = solver_del.query(i);
                    int best = 0;
                    for (int j = 1; j <= i - k; ++j)
                        if (brute[j] + W[j][i] < brute[best] + W[best][i]) best = j;
                    assert(got == best);
                    dp[i] = dp[got] + W[got][i] + extra[i];
                    brute[i] = brute[best] + W[best][i] + extra[i];
                }
            }
        }
    }

    // 3. 4-arg find_split with SegmentTree::range_left_search
    //    dp[i] = min_{0 <= j < i} (dp[j] + m[j] * A[i] + b[j]), where A[i] is non-decreasing
    //    and m[j] is strictly increasing => u <= v at x iff (m[v] - m[u]) * A[x] >= (dp[u] + b[u]) - (dp[v] + b[v]).
    for (int tc = 0; tc < 50; ++tc) {
        int n = int(rng() % 80) + 1;
        std::vector<long long> A(n + 1, 0), slope(n, 0), intercept(n, 0);
        for (int i = 1; i <= n; ++i) A[i] = A[i - 1] + int(rng() % 5);
        slope[0] = int(rng() % 5) + 1;
        for (int j = 1; j < n; ++j) slope[j] = slope[j - 1] + int(rng() % 5) + 1;
        for (int j = 0; j < n; ++j) intercept[j] = int(rng() % 41) - 20;

        SimpleSeg seg(A);
        std::vector<long long> dp(n + 1, 0), brute(n + 1, 0);
        auto eval = [&](int i, int j) { return dp[j] + slope[j] * A[i] + intercept[j]; };

        MonotoneConcave1D1D solver(n, [&](int u, int v, int l, int r) {
            long long num = (dp[u] + intercept[u]) - (dp[v] + intercept[v]);
            long long den = slope[v] - slope[u]; // > 0
            // Need den * A[x] >= num <=> A[x] >= ceil(num / den)
            long long q = num >= 0 ? (num + den - 1) / den : -((-num) / den);
            return seg.range_left_search([&](long long node_max) {
                return node_max >= q;
            }, l, r);
        });

        for (int i = 1; i <= n; ++i) {
            int got = solver.query(i);
            int best = 0;
            for (int j = 1; j < i; ++j)
                if (brute[j] + slope[j] * A[i] + intercept[j] < brute[best] + slope[best] * A[i] + intercept[best])
                    best = j;
            assert(got == best);
            dp[i] = eval(i, got);
            brute[i] = brute[best] + slope[best] * A[i] + intercept[best];
        }
    }

    // 4. Manual push + get_argmin (multiple pushes / skipped rows)
    for (int tc = 0; tc < 30; ++tc) {
        int n = int(rng() % 30) + 1;
        int m = int(rng() % 30) + 1;
        std::vector<std::vector<long long>> M(n, std::vector<long long>(m, 0));
        for (int i = 0; i < n; ++i) M[i][0] = int(rng() % 11) - 5;
        for (int j = 0; j < m; ++j) M[0][j] = int(rng() % 11) - 5;
        for (int i = 1; i < n; ++i)
            for (int j = 1; j < m; ++j)
                M[i][j] = M[i][j - 1] + M[i - 1][j] - M[i - 1][j - 1] + int(rng() % 4);

        MonotoneConcave1D1D solver(n, [&](int r, int c) { return M[r][c]; }, std::less<>(), 0);
        std::vector<int> pushed;
        int nxt = 0;
        for (int r = 0; r < n; ++r) {
            int cnt = (r == 0 ? 1 : int(rng() % 3));
            while (cnt-- && nxt < m) {
                solver.push(nxt);
                pushed.push_back(nxt);
                ++nxt;
            }
            int got = solver.get_argmin();
            int best = pushed[0];
            for (int c : pushed)
                if (M[r][c] < M[r][best]) best = c;
            assert(got == best);
        }
    }
}

int main() {
    test();
    int a, b;
    std::cin >> a >> b;
    std::cout << a + b << "\n";
}
