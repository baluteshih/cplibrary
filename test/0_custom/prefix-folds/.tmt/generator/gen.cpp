#include "testlib.h"

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char **argv) {
    registerGen(argc, argv, 1);
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    const int limit = 1'000'000'000;
    const std::string mode = opt<std::string>(1);
    const int n = opt<int>(2);
    const int q = opt<int>(3);
    std::vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        if (mode == "ascending" || mode == "long") {
            a[i] = i - n / 2;
        }
        else if (mode == "descending") {
            a[i] = n / 2 - i;
        }
        else if (mode == "equal") {
            a[i] = -7;
        }
        else if (mode == "plateau") {
            a[i] = i / 14 - n / 28;
        }
        else if (mode == "extreme") {
            a[i] = i % 2 == 0 ? -limit : limit;
        }
        else if (mode == "negative") {
            a[i] = rnd.next(-limit, -1);
        }
        else if (mode == "wide") {
            a[i] = rnd.next(-limit, limit);
        }
        else {
            a[i] = rnd.next(-5, 5);
        }
    }
    std::cout << n << ' ' << q << '\n';
    for (int i = 0; i < n; ++i) {
        std::cout << a[i] << (i + 1 == n ? '\n' : ' ');
    }
    for (int i = 0; i < q; ++i) {
        if (mode == "long") {
            if (i % 2 == 0) {
                std::cout << "RUN 0 " << n << '\n';
            }
            else {
                std::cout << "FOLD 0 " << n << ' ' << limit << '\n';
            }
            continue;
        }
        if (mode == "scan" && i >= q - n) {
            int pos = i - (q - n);
            std::cout << "RUN " << pos << ' ' << pos + 1 << '\n';
            continue;
        }
        int l = rnd.next(0, n - 1);
        int r = rnd.next(l + 1, n);
        if (i % 6 == 0) {
            l = 0;
            r = n;
        }
        else if (mode == "nested") {
            l = (i / 2) % ((n + 1) / 2);
            r = n - l;
        }
        else if (mode == "wide") {
            l = rnd.next(0, n / 4);
            r = rnd.next(n - n / 4, n);
        }
        if (i % 2 == 1) {
            std::cout << "RUN " << l << ' ' << r << '\n';
            continue;
        }
        int x = rnd.any(a);
        if (i % 10 == 0) {
            x = limit;
        }
        else if (i % 10 == 2) {
            x = -limit;
        }
        else if (i % 10 == 4) {
            x = std::max(-limit, x - 1);
        }
        else if (mode == "wide") {
            x = limit - rnd.next(1, 1'000'000);
        }
        if (i % 34 == 32) {
            r = l;
        }
        std::cout << "FOLD " << l << ' ' << r << ' ' << x << '\n';
    }
}
