#define PROBLEM "https://judge.yosupo.jp/problem/set_xor_min"
#include "assumption.hpp"

#include "String/XorTrie.hpp"

int main() {
    std::ios::sync_with_stdio(0), std::cin.tie(0);
    int q;
    std::cin >> q;
    XorTrie<unsigned, 30> trie;
    while (q--) {
        int op;
        unsigned x;
        std::cin >> op >> x;
        if (op == 0) {
            if (!trie.count(x)) trie.insert(x);
        }
        else if (op == 1) trie.erase(x);
        else std::cout << trie.min_xor(x) << '\n';
    }
}
