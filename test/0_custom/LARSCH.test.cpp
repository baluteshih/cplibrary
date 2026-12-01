#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "assumption.hpp"

#include "Sequence/LARSCH.hpp"

struct OnlyLess {
    long long v;
    bool operator<(const OnlyLess &o) const { return v < o.v; }
};

void test() {
    std::mt19937_64 rng(880301);

    // 1. Edge cases: n = 0, n = 1, custom struct with only operator<
    {
        LARSCH l0(0, [](int, int) { return 0; });
        (void)l0;
        LARSCH l1(1, [](int, int) { return OnlyLess{0}; });
        assert(l1.query(1) == 0);
        LARSCH l1_r0(1, [](int, int) { return OnlyLess{0}; }, std::less<>(), 0);
        assert(l1_r0.query(0) == 0);
    }

    // 2. Random convex/concave Monge online 1D/1D DP (including ties & non-power-of-2 sizes)
    for (int n : {1, 2, 3, 4, 5, 6, 7, 8, 9, 15, 16, 17, 31, 32, 33, 64, 100}) {
        for (int tc = 0; tc < 10; ++tc) {
            // Generate random convex Monge weight matrix W[j][i] for 0 <= j <= i <= n
            std::vector<std::vector<long long>> W(n + 1, std::vector<long long>(n + 1, 0));
            for (int i = 0; i <= n; ++i) W[0][i] = int(rng() % 21) - 10;
            for (int j = 0; j <= n; ++j) W[j][0] = int(rng() % 21) - 10;
            for (int j = 1; j <= n; ++j)
                for (int i = 1; i <= n; ++i) {
                    long long d = int(rng() % 5); // cross-diff <= 0 => convex Monge
                    W[j][i] = W[j][i - 1] + W[j - 1][i] - W[j - 1][i - 1] - d;
                }

            // 2a. Minimization DP: dp[i] = min_{0 <= j < i} (dp[j] + W[j][i]) + extra[i]
            std::vector<long long> extra(n + 1);
            for (int i = 0; i <= n; ++i) extra[i] = int(rng() % 11) - 5;

            std::vector<long long> dp(n + 1, 0), brute(n + 1, 0);
            dp[0] = brute[0] = extra[0];
            auto f_min = [&](int i, int j) {
                assert(0 <= j && j < i && i <= n);
                return dp[j] + W[j][i];
            };
            LARSCH solver_min(n, f_min);
            for (int i = 1; i <= n; ++i) {
                int got = solver_min.query(i);
                int best = 0;
                for (int j = 1; j < i; ++j)
                    if (brute[j] + W[j][i] < brute[best] + W[best][i]) best = j;
                assert(got == best);
                dp[i] = dp[got] + W[got][i] + extra[i];
                brute[i] = brute[best] + W[best][i] + extra[i];
            }

            // 2b. Maximization DP with std::greater<>() on negated W (concave Monge)
            std::fill(dp.begin(), dp.end(), 0);
            std::fill(brute.begin(), brute.end(), 0);
            dp[0] = brute[0] = extra[0];
            auto f_max = [&](int i, int j) {
                assert(0 <= j && j < i && i <= n);
                return dp[j] - W[j][i];
            };
            LARSCH solver_max(n, f_max, std::greater<>());
            for (int i = 1; i <= n; ++i) {
                int got = solver_max.query(i);
                int best = 0;
                for (int j = 1; j < i; ++j)
                    if (brute[j] - W[j][i] > brute[best] - W[best][i]) best = j;
                assert(got == best);
                dp[i] = dp[got] - W[got][i] + extra[i];
                brute[i] = brute[best] - W[best][i] + extra[i];
            }

            // 2c. r0 = 0 (0 <= j <= i, i = 0..n-1) with select(i, u, v)
            LARSCH solver_sel(n, [&](int i, int u, int v) {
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

            // 2d. Delayed transition r0 = k (0 <= j <= i - k, i = k..n)
            if (n >= 3) {
                int k = int(rng() % (n - 1)) + 2;
                std::fill(dp.begin(), dp.end(), 0);
                std::fill(brute.begin(), brute.end(), 0);
                for (int i = 0; i < k; ++i) dp[i] = brute[i] = extra[i];
                auto f_del = [&](int i, int j) {
                    assert(0 <= j && j <= i - k && i <= n);
                    return dp[j] + W[j][i];
                };
                LARSCH solver_del(n - k + 1, f_del, std::less<>(), k);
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

    // 3. Manual push + get_argmin (irregular / skipped columns + multiple pushes per row)
    for (int tc = 0; tc < 50; ++tc) {
        int n = int(rng() % 40) + 1;
        int m = int(rng() % 40) + 1;
        std::vector<std::vector<long long>> M(n, std::vector<long long>(m, 0));
        for (int i = 0; i < n; ++i) M[i][0] = int(rng() % 11) - 5;
        for (int j = 0; j < m; ++j) M[0][j] = int(rng() % 11) - 5;
        for (int i = 1; i < n; ++i)
            for (int j = 1; j < m; ++j) {
                long long d = int(rng() % 4);
                M[i][j] = M[i][j - 1] + M[i - 1][j] - M[i - 1][j - 1] - d;
            }

        LARSCH solver(n, [&](int r, int c) { return M[r][c]; }, std::less<>(), 0);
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
