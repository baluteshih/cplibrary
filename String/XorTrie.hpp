#pragma once

#include "String/Automaton.hpp"

template<std::unsigned_integral T = unsigned int, int Bits = std::numeric_limits<T>::digits>
class XorTrie : private Automaton<trans::Ints<2>, int> {
    static_assert(0 < Bits && Bits <= std::numeric_limits<T>::digits);
    static constexpr T max_key = std::numeric_limits<T>::max() >> (std::numeric_limits<T>::digits - Bits);
    static constexpr int root = 0;
    T mask = 0; // A path spelling p represents the value p ^ mask.

    int count_state(int u) const { return u == -1 ? 0 : (*this)[u]; }
    int leaf(T x, std::array<int, Bits> *path = nullptr) const {
        if (x > max_key) return -1;
        x ^= mask;
        int u = root;
        for (int i = Bits - 1; i >= 0; --i) {
            if (path) (*path)[i] = u;
            u = next(u, (x >> i) & 1);
            if (u == -1) return -1;
        }
        return u;
    }

public:
    int size() const { return (*this)[root]; }
    bool empty() const { return size() == 0; }
    int count(T x) const { return count_state(leaf(x)); }

    void insert(T x) {
        assert(x <= max_key && size() < std::numeric_limits<int>::max());
        x ^= mask;
        int u = root;
        ++(*this)[u];
        for (int i = Bits - 1; i >= 0; --i) {
            u = ensure(u, (x >> i) & 1);
            ++(*this)[u];
        }
    }
    bool erase(T x) {
        std::array<int, Bits> path;
        int u = leaf(x, &path);
        if (!count_state(u)) return false;
        --(*this)[u];
        for (int v : path) --(*this)[v];
        return true;
    }
    void xor_all(T x) {
        assert(x <= max_key);
        mask ^= x;
    }

    // Zero-based rank among the XOR results, counting duplicates.
    T kth_xor(T x, int k) const {
        assert(0 <= k && k < size());
        T result = x & ~max_key;
        x ^= mask;
        int u = root;
        for (int i = Bits - 1; i >= 0; --i) {
            int b = (x >> i) & 1;
            int v = next(u, b), cnt = count_state(v);
            if (k < cnt) u = v;
            else {
                k -= cnt;
                result |= T(1) << i;
                u = next(u, b ^ 1);
            }
        }
        return result;
    }
    T kth(int k) const { return kth_xor(0, k); }
    T min_xor(T x) const { return kth_xor(x, 0); }
    T max_xor(T x) const { return kth_xor(x, size() - 1); }

    template<std::integral U>
    int count_xor_less(T x, U k) const {
        if (k <= 0) return 0;
        // All results share the high bits of x. Compare before narrowing k.
        using Wide = std::common_type_t<T, U>;
        if ((Wide(x) ^ Wide(k)) > max_key) return Wide(x) < Wide(k) ? size() : 0;
        x ^= mask;
        int u = root, ans = 0;
        for (int i = Bits - 1; i >= 0 && u != -1; --i) {
            int b = (x >> i) & 1;
            if ((T(k) >> i) & 1) {
                ans += count_state(next(u, b));
                b ^= 1;
            }
            u = next(u, b);
        }
        return ans;
    }
    int order_of_key(std::integral auto x) const { return count_xor_less(0, x); }
};
