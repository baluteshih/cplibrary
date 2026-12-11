#pragma once

#include "Algebra/Monoid/max_v.hpp"
#include "DataStructure/SegmentTree.hpp"

// Enumerate distinct subsequences in lexicographic order, including the empty one.
template<typename T>
struct DistinctSubsequenceRange {
    std::vector<T> arr;
    std::vector<int> order, nxt;
    mutable std::optional<SegmentTree<max_v<int>>> seg;

    DistinctSubsequenceRange(std::vector<T> data) : arr(std::move(data)) {
        int n = arr.size();
        if (!n) return;
        order.resize(n);
        std::iota(order.begin(), order.end(), 0);
        std::stable_sort(order.begin(), order.end(), [&](int i, int j) {
            return arr[i] < arr[j];
        });
        // Skip all occurrences of the current value when visiting a sibling.
        nxt.resize(n);
        for (int i = n - 1; i >= 0; --i)
            nxt[i] = i + 1 == n || arr[order[i]] < arr[order[i + 1]] ? i + 1 : nxt[i + 1];
        seg.emplace(n, [&](int i) { return max_v<int>(order[i]); });
    }
    struct Iterator {
        const DistinctSubsequenceRange &range;
        struct State {
            int depth, start, rank;
        };
        std::vector<State> st;
        std::vector<T> sub;
        bool done = false;
        const std::vector<T>& operator*() const { return sub; }
        Iterator& operator++() {
            if (st.empty()) {
                done = true;
                return *this;
            }
            auto [depth, start, rank] = st.back();
            st.pop_back();
            while (int(sub.size()) > depth) sub.pop_back();
            int pos = range.order[rank];
            sub.push_back(range.arr[pos]);
            auto push = [&](int d, int l, int i) {
                int n = range.arr.size();
                if (l == n || i == n) return;
                // Stable order selects the earliest feasible occurrence of each value.
                int j = range.seg->range_left_search([&](auto v) { return v.val >= l; }, i, n);
                if (j < n) st.push_back({d, l, j});
            };
            push(depth, start, range.nxt[rank]);
            push(depth + 1, pos + 1, 0);
            return *this;
        }
        bool operator!=(std::default_sentinel_t) const { return !done; }
    };
    Iterator begin() const {
        Iterator it{*this, {}, {}};
        if (!arr.empty()) it.st.push_back({0, 0, 0});
        return it;
    }
    std::default_sentinel_t end() const { return {}; }
};

template<std::ranges::range R>
auto distinct_subsequences(const R &arr) {
    using T = std::ranges::range_value_t<R>;
    return DistinctSubsequenceRange<T>(std::vector<T>(std::begin(arr), std::end(arr)));
}
