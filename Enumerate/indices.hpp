#pragma once

template<std::size_t K>
struct IndicesRange {
    using Index = std::array<int, K>;
    Index shape;
    struct Iterator {
        Index shape, cur;
        bool done;
        constexpr const Index& operator*() const { return cur; }
        constexpr Iterator& operator++() {
            for (int i = int(K) - 1; i >= 0; --i) {
                if (++cur[i] < shape[i]) return *this;
                cur[i] = 0;
            }
            done = true;
            return *this;
        }
        constexpr bool operator!=(std::default_sentinel_t) const { return !done; }
    };
    constexpr Iterator begin() const {
        return {shape, {}, std::ranges::find(shape, 0) != shape.end()};
    }
    constexpr std::default_sentinel_t end() const { return {}; }
};

template<std::integral... Args>
constexpr auto indices(Args... args) {
    assert(((0 <= args && args <= INT_MAX) && ...));
    return IndicesRange<sizeof...(Args)>{{int(args)...}};
}

template<std::size_t K>
constexpr auto indices(const std::array<int, K> &shape) {
    assert(std::ranges::all_of(shape, [](int n) { return n >= 0; }));
    return IndicesRange<K>{shape};
}
