#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "assumption.hpp"

#include "Sequence/monge_k_link_shortest_path.hpp"

void test() {
    std::mt19937_64 rng(880301);

    // 1. Paper Example (Table 2, Section 3.3):
    //    k = 4, w(i, j) = (x[j] - x[i])^2, x = {0, 1, 2, 9, 10, 11, 12, 13, 14}
    {
        std::vector<long long> x = {0, 1, 2, 9, 10, 11, 12, 13, 14};
        auto w = [&](int i, int j) {
            long long d = x[j] - x[i];
            return d * d;
        };
        auto [cost, path] = monge_k_link_shortest_path(8, 4, w);
        assert(cost == 66);
        assert(int(path.size()) == 5 && path.front() == 0 && path.back() == 8);
        long long check = 0;
        for (int i = 0; i < 4; ++i) {
            assert(path[i] < path[i + 1]);
            check += w(path[i], path[i + 1]);
        }
        assert(check == cost);
    }

    // 2. Exhaustive small n & all k in [1, n]:
    //    Compare against O(n^2 k) brute-force DP across:
    //    - random concave Monge graphs (with heavy ties / collinearity)
    //    - degenerate all-zero / linear / constant-slope graphs (maximum collinearity)
    //    - both minimize = true and minimize = false
    for (int n : {1, 2, 3, 4, 5, 6, 7, 8, 9, 12, 16, 25}) {
        for (int mode = 0; mode < 4; ++mode) {
            // Build concave Monge weight matrix W[i][j] (0 <= i < j <= n)
            // Condition: W[a][c] + W[b][d] <= W[a][d] + W[b][c]
            // <=> cross-diff W[b][d] - W[b][c] - W[a][d] + W[a][c] <= 0
            std::vector<std::vector<long long>> W(n + 1, std::vector<long long>(n + 1, 0));
            if (mode == 0) {
                // Random concave Monge with moderate cross-diffs (some zeros => ties)
                for (int i = 0; i <= n; ++i) W[0][i] = int(rng() % 21) - 10;
                for (int i = 0; i <= n; ++i) W[i][0] = int(rng() % 21) - 10;
                for (int i = 1; i <= n; ++i)
                    for (int j = 1; j <= n; ++j)
                        W[i][j] = W[i][j - 1] + W[i - 1][j] - W[i - 1][j - 1] - int(rng() % 4);
            } else if (mode == 1) {
                // Heavy ties: cross-diffs mostly 0 or -1
                for (int i = 1; i <= n; ++i)
                    for (int j = 1; j <= n; ++j)
                        W[i][j] = W[i][j - 1] + W[i - 1][j] - W[i - 1][j - 1] - int(rng() % 2);
            } else if (mode == 2) {
                // All-zero / affine weights (every path of length k has identical cost!)
                std::vector<long long> a(n + 1), b(n + 1);
                for (int i = 0; i <= n; ++i) a[i] = int(rng() % 11) - 5, b[i] = int(rng() % 11) - 5;
                for (int i = 0; i <= n; ++i)
                    for (int j = i + 1; j <= n; ++j)
                        W[i][j] = a[i] + b[j];
            } else {
                // 1D k-medians cost on sorted array with duplicates
                std::vector<long long> x(n), pref(n + 1, 0);
                for (int i = 0; i < n; ++i) x[i] = int(rng() % 7);
                std::sort(x.begin(), x.end());
                for (int i = 0; i < n; ++i) pref[i + 1] = pref[i] + x[i];
                for (int i = 0; i < n; ++i)
                    for (int j = i + 1; j <= n; ++j) {
                        int mid = (i + j) / 2;
                        long long left = x[mid] * (mid - i) - (pref[mid] - pref[i]);
                        long long right = (pref[j] - pref[mid]) - x[mid] * (j - mid);
                        W[i][j] = left + right;
                    }
            }

            // Brute-force O(n^2 * n) DP for all k = 1..n
            constexpr long long INF = (1LL << 60);
            std::vector<std::vector<long long>> dp(n + 1, std::vector<long long>(n + 1, INF));
            dp[0][0] = 0;
            for (int kk = 1; kk <= n; ++kk)
                for (int i = kk; i <= n; ++i)
                    for (int j = kk - 1; j < i; ++j)
                        dp[kk][i] = std::min(dp[kk][i], dp[kk - 1][j] + W[j][i]);

            for (int k = 1; k <= n; ++k) {
                auto [cost, path] = monge_k_link_shortest_path(n, k, [&](int i, int j) {
                    assert(0 <= i && i < j && j <= n);
                    return W[i][j];
                });
                assert(cost == dp[k][n]);
                assert(int(path.size()) == k + 1 && path.front() == 0 && path.back() == n);
                long long sum = 0;
                for (int i = 0; i < k; ++i) {
                    assert(path[i] < path[i + 1]);
                    sum += W[path[i]][path[i + 1]];
                }
                assert(sum == cost);

                // Also test minimize = false on negated W with explicit SumT / CalcT
                auto [max_cost, max_path] = monge_k_link_shortest_path<false, long long, __int128>(
                    n, k, [&](int i, int j) { return -W[i][j]; }
                );
                assert(max_cost == -dp[k][n]);
                assert(int(max_path.size()) == k + 1 && max_path.front() == 0 && max_path.back() == n);
                long long max_sum = 0;
                for (int i = 0; i < k; ++i) {
                    assert(max_path[i] < max_path[i + 1]);
                    max_sum += -W[max_path[i]][max_path[i + 1]];
                }
                assert(max_sum == max_cost);
            }
        }
    }

    // 3. Large-weight stress test (|w(i, j)| up to ~1e12, needs __int128 CalcT)
    {
        int n = 60;
        std::vector<long long> x(n + 1, 0);
        for (int i = 1; i <= n; ++i) x[i] = x[i - 1] + int(rng() % 100000);
        auto w = [&](int i, int j) -> long long {
            long long d = x[j] - x[i];
            return d * d;
        };
        constexpr long long INF = (1LL << 62);
        std::vector<std::vector<long long>> dp(n + 1, std::vector<long long>(n + 1, INF));
        dp[0][0] = 0;
        for (int kk = 1; kk <= n; ++kk)
            for (int i = kk; i <= n; ++i)
                for (int j = kk - 1; j < i; ++j)
                    dp[kk][i] = std::min(dp[kk][i], dp[kk - 1][j] + w(j, i));

        for (int k : {1, 2, 3, 10, 29, 30, 31, 50, 58, 59, 60}) {
            auto [cost, path] = monge_k_link_shortest_path<true, long long, __int128>(n, k, w);
            assert(cost == dp[k][n]);
            assert(int(path.size()) == k + 1 && path.front() == 0 && path.back() == n);
            long long sum = 0;
            for (int i = 0; i < k; ++i) {
                assert(path[i] < path[i + 1]);
                sum += w(path[i], path[i + 1]);
            }
            assert(sum == cost);
        }
    }
}

int main() {
    test();
    int a, b;
    std::cin >> a >> b;
    std::cout << a + b << "\n";
}
