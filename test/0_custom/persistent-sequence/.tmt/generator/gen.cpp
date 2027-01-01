#include "testlib.h"

#include <iostream>
#include <string>
#include <vector>

int main(int argc, char **argv) {
    registerGen(argc, argv, 1);
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    const std::string mode = opt<std::string>(1);
    const int q = opt<int>(2);
    const int base = opt<int>(3);
    std::vector<int> length(q + 1);
    std::cout << q << '\n';
    for (int i = 1; i <= q; ++i) {
        if (i <= base) {
            int x = mode == "large" ? 10'000 : rnd.next(-10'000, 10'000);
            std::cout << i - 1 << " INS " << i - 1 << ' ' << x << '\n';
            length[i] = i;
            continue;
        }
        const int step = i - base;
        int v = i - 1;
        if (mode == "fork" && step % 7 == 1) {
            v = base;
        }
        if (mode == "random") {
            v = rnd.next(0, i - 1);
        }
        if (mode == "history" && step % 6 == 0) {
            v = rnd.next(base, i - 1);
        }
        const int n = length[v];
        length[i] = n;
        std::cout << v << ' ';
        if (mode == "large") {
            if (step % 5 == 0 || i == q) {
                std::cout << "ASK 0 " << n << '\n';
            }
            else {
                std::cout << "REFLECT 0 " << n << ' ' << (step % 5 % 2 ? -10'000 : 10'000) << '\n';
            }
            continue;
        }
        int op = rnd.next(100);
        if (mode == "fork") {
            constexpr int cycle[] = {99, 60, 40, 60, 99, 0, 25};
            op = cycle[step % 7];
        }
        if (mode == "nested") {
            op = step % 3 == 0 ? 99 : step % 3 == 1 ? 40 : 60;
        }
        if (mode == "ends") {
            op = step % 4 == 0 ? 99 : n == 0 || (step / 17) % 2 == 0 ? 0 : 25;
        }
        if (mode == "empty") {
            op = step % 3 == 0 ? 99 : step % 2 == 0 ? 60 : 40;
        }
        if ((n == 0 && mode != "empty") || op < 32) {
            bool insert = n == 0 || op < 18;
            int limit = insert ? n : n - 1;
            int p = mode == "ends" ? (step % 2 ? 0 : limit) : rnd.next(0, limit);
            if (insert) {
                int x = rnd.next(-10'000, 10'000);
                std::cout << "INS " << p << ' ' << x << '\n';
                ++length[i];
            }
            else {
                std::cout << "DEL " << p << '\n';
                --length[i];
            }
            continue;
        }
        int l = rnd.next(0, n);
        int r = rnd.next(l, n);
        if (mode == "nested") {
            int margin = step / 3 % (n / 2 + 1);
            l = margin;
            r = n - margin;
        }
        else if (mode == "fork" && (step % 7 == 1 || step % 7 == 2)) {
            l = 0;
            r = n;
        }
        else if (mode == "chain" && step % 4) {
            l = rnd.next(0, n / 4);
            r = rnd.next(n - n / 4, n);
        }
        if (op < 54) {
            std::cout << "REV " << l << ' ' << r << '\n';
        }
        else if (op < 78) {
            int b = rnd.next(-10'000, 10'000);
            std::cout << "REFLECT " << l << ' ' << r << ' ' << b << '\n';
        }
        else {
            std::cout << "ASK " << l << ' ' << r << '\n';
        }
    }
}
