#pragma once

template<typename T>
struct PermutationRange {
    std::vector<T> arr;
    struct Iterator {
        std::vector<T> p;
        bool done = false;
        const std::vector<T>& operator*() const { return p; }
        Iterator& operator++() {
            done = !std::next_permutation(p.begin(), p.end());
            return *this;
        }
        bool operator!=(std::default_sentinel_t) const { return !done; }
    };
    Iterator begin() const { return {arr}; }
    std::default_sentinel_t end() const { return {}; }
};

inline auto permutations(int l, int r) {
    assert(l <= r);
    std::vector<int> p(r - l);
    std::iota(p.begin(), p.end(), l);
    return PermutationRange<int>{std::move(p)};
}

inline auto permutations(int n) {
    return permutations(0, n);
}

template<std::ranges::range R>
auto permutations(const R &arr) {
    using T = std::ranges::range_value_t<R>;
    std::vector<T> p(std::begin(arr), std::end(arr));
    std::sort(p.begin(), p.end());
    return PermutationRange<T>{std::move(p)};
}
