#include "testlib.h"

#include <iostream>
#include <limits>
#include <string>

int main(int argc, char **argv) {
    registerGen(argc, argv, 1);
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    const std::string mode = opt<std::string>(1);
    const int q = opt<int>(2);
    const int span = opt<int>(3);
    const int base = q / 3;
    std::cout << q << '\n';
    for (int i = 1; i <= q; ++i) {
        int v = i - 1;
        int x = rnd.next(-span, span);
        int t = rnd.next(100);
        if (mode == "empty") {
            std::cout << v << " KTH " << i << '\n';
            continue;
        }
        if (mode == "fork" && i > base && i % 4 == 1) {
            v = base;
        }
        if (mode == "random") {
            v = rnd.next(0, i - 1);
        }
        if (mode == "old" && i > base && t < 40) {
            v = rnd.next(base, i - 1);
        }
        if (mode == "limits") {
            const int pick = rnd.next(4);
            x = pick < 2 ? std::numeric_limits<int>::min() + pick
                         : std::numeric_limits<int>::max() - (pick - 2);
            v = rnd.next(i / 2, i - 1);
        }
        if (mode == "sorted" || mode == "reverse") {
            int key = (mode == "sorted" ? 1 : -1) * i;
            if (i <= q / 2) {
                std::cout << v << " ADD " << key << '\n';
            }
            else if (i % 2 == 0) {
                std::cout << v << " ASK " << key / 2 << '\n';
            }
            else {
                std::cout << v << " KTH " << q - i << '\n';
            }
            continue;
        }
        if ((mode == "old" || mode == "fork" || mode == "chain") && i <= base) {
            t = 0;
        }
        if (t < 36) {
            std::cout << v << " ADD " << x << '\n';
        }
        else if (t < 58) {
            std::cout << v << " DEL " << x << '\n';
        }
        else if (t < 80) {
            int k = rnd.next(0, v / 2);
            if (t == 58) {
                k = q;
            }
            std::cout << v << " KTH " << k << '\n';
        }
        else {
            std::cout << v << " ASK " << x << '\n';
        }
    }
}
