#define PROBLEM "https://judge.yosupo.jp/problem/division_of_hex_big_integers"
#include "assumption.hpp"

#include "Misc/BinaryBigInteger.hpp"

void solve() {
    BinaryBigInteger a, b;
    std::cin >> a >> b;
    auto [q, r] = a.divmod(b);
    std::cout << q << " " << r << "\n";
}

int main() {
    std::ios::sync_with_stdio(0), std::cin.tie(0);
    int t;
    std::cin >> t;
    while (t--) {
        solve();
    }
}
