#define PROBLEM "https://judge.yosupo.jp/problem/min_plus_convolution_convex_convex"
#include "assumption.hpp"

#include "Sequence/SMAWK.hpp"

int main() {
    std::ios::sync_with_stdio(0), std::cin.tie(0);
    int n, m;
    std::cin >> n >> m;
    std::vector<int> a(n), b(m);
    for (int &i : a)
        std::cin >> i;
    for (int &i : b)
        std::cin >> i;
    auto select = [&](int i, int u, int v) {
        if (i - u >= n) return true;
        if (i - v < 0) return false;
        return b[v] + a[i - v] < b[u] + a[i - u];
    };
    auto c = SMAWK(n + m - 1, m, select);
    for (int i = 0; i < int(c.size()); ++i)
        std::cout << b[c[i]] + a[i - c[i]] << " \n"[i + 1 == int(c.size())];
}
