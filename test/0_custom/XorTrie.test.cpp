#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "assumption.hpp"

#include "String/XorTrie.hpp"

template<typename T, int Bits = std::numeric_limits<T>::digits>
void check() {
    constexpr T mask = std::numeric_limits<T>::max() >> (std::numeric_limits<T>::digits - Bits);
    std::mt19937_64 rng(880301);
    XorTrie<T, Bits> trie;
    std::vector<T> values;
    for (int step = 0; step < 5000; ++step) {
        T x = rng() & mask;
        if (!values.empty() && rng() % 2) x = values[rng() % values.size()];
        int op = rng() % 5;
        if (op < 2 && values.size() < 50) {
            trie.insert(x);
            values.push_back(x);
        }
        else if (op == 4) {
            trie.xor_all(x);
            for (T &v : values) v ^= x;
        }
        else {
            auto it = std::ranges::find(values, x);
            bool erased = trie.erase(x);
            assert(erased == (it != values.end()));
            if (it != values.end()) values.erase(it);
        }
        std::ranges::sort(values);
        assert(trie.empty() == values.empty() && trie.size() == int(values.size()));
        assert(trie.count(x) == std::ranges::count(values, x));
        assert(trie.order_of_key(x) == std::ranges::lower_bound(values, x) - values.begin());

        T q = rng();
        std::vector<T> results = values;
        for (T &v : results) v ^= q;
        std::ranges::sort(results);
        T bound = rng();
        if (!results.empty()) {
            int k = rng() % results.size();
            assert(trie.kth(k) == values[k] && trie.kth_xor(q, k) == results[k]);
            assert(trie.min_xor(q) == results.front() && trie.max_xor(q) == results.back());
            if (rng() % 2) bound = results[k];
        }
        assert(trie.count_xor_less(q, bound) == std::ranges::lower_bound(results, bound) - results.begin());
    }
}

void boundaries() {
    XorTrie<unsigned, 4> small;
    small.xor_all(9);
    small.insert(1);
    small.insert(1);
    small.insert(15);
    small.xor_all(3);
    assert(small.count(2) == 2 && small.count(18) == 0);
    assert(!small.erase(18) && small.size() == 3);
    assert(small.order_of_key(-1) == 0 && small.order_of_key(16) == 3);
    assert(small.count_xor_less(32, 34) == 0 && small.count_xor_less(32, 35) == 2);
    assert(small.min_xor(32) == 34 && small.max_xor(32) == 44);
    assert(small.erase(2) && small.erase(2) && !small.erase(2));
    assert(small.min_xor(0) == 12 && small.erase(12) && small.empty());
    small.xor_all(15);
    small.insert(13);
    assert(small.kth(0) == 13 && small.count(13) == 1);

    XorTrie<> full;
    full.insert(0);
    full.insert(UINT_MAX);
    assert(full.order_of_key(1ULL + UINT_MAX) == 2);
    assert(full.count_xor_less(UINT_MAX, 1) == 1);

    XorTrie<unsigned long long> wide;
    wide.insert(0);
    wide.insert(1ULL << 63);
    wide.insert(ULLONG_MAX);
    wide.xor_all(ULLONG_MAX);
    assert(wide.kth(0) == 0 && wide.kth(1) == LLONG_MAX && wide.kth(2) == ULLONG_MAX);
    assert(wide.count_xor_less(0, ULLONG_MAX) == 2);
    assert(wide.count_xor_less(0, __uint128_t(1) << 64) == 3);
}

int main() {
    boundaries();
    check<unsigned char, 1>();
    check<unsigned char>();
    check<unsigned, 5>();
    check<unsigned, 30>();
    check<unsigned>();
    check<unsigned long long>();
    int a, b;
    if (std::cin >> a >> b) std::cout << a + b << '\n';
}
