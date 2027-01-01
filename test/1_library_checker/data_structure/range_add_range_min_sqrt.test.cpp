#define PROBLEM "https://judge.yosupo.jp/problem/range_add_range_min"
#include "assumption.hpp"

#include "DataStructure/SqrtDecomposition.hpp"
#include "Algebra/Acted_Monoid/min_v-add.hpp"

int main() {
    std::ios::sync_with_stdio(0), std::cin.tie(0);
    int n, q;
    std::cin >> n >> q;
    std::vector<min_v<long long>> arr(n);
    for (auto &v : arr)
        std::cin >> v;
    auto sq = SqrtDecomposition::triangular(n);
    std::vector<add_tag<long long>> lazy(sq.block_count());
    std::vector<min_v<long long>> ans(sq.block_count());

    auto rebuild = [&](int b) {
        auto [l, r] = sq.block_range(b);
        ans[b] = std::accumulate(arr.begin() + l, arr.begin() + r, min_v<long long>());
        ans[b] += lazy[b];
    };

    for (int b = 0; b < sq.block_count(); ++b)
        rebuild(b);

    while (q--) {
        int type, l, r;
        std::cin >> type >> l >> r;
        if (type == 0) {
            add_tag<long long> x;
            std::cin >> x.a;
            sq.work_range(l, r, [&](int b) {
                ans[b] += x;
                lazy[b] += x;
            }, [&](int b, int L, int R) {
                for (int i = L; i < R; ++i)
                    arr[i] += x;
                rebuild(b);
            });
        }
        else {
            min_v<long long> val = min_v<long long>();
            sq.work_range(l, r, [&](int b) {
                val = val + ans[b];
            }, [&](int b, int L, int R) {
                auto part = std::accumulate(arr.begin() + L, arr.begin() + R, min_v<long long>());
                part += lazy[b];
                val = val + part;
            });
            std::cout << val << "\n";
        }
    }
}
