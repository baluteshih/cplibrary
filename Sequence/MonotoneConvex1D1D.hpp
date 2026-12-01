#pragma once

#include "Sequence/monotone_split.hpp"

// Online 1D/1D DP with non-decreasing optimal decision (Convex Min / Concave Max).
// Supports:
// - f(r, c): value function, compared by comp (default std::less<> -> leftmost min)
// - select(r, u, v): for u < v, returns true iff v is strictly better than u in row r
// - find_split(u, v, l, r): smallest x in [l, r) where v is strictly better than u, else r
template<typename F, typename Compare = std::less<>>
struct MonotoneConvex1D1D {
    int r0, cur, r_end;
    F f;
    Compare comp;
    std::deque<std::pair<int, int>> dq; // {col, start_row}

    MonotoneConvex1D1D(int _n, F _f, Compare _comp = Compare(), int _r0 = 1)
        : r0(_r0), cur(_r0), r_end(_r0 + _n), f(std::move(_f)), comp(std::move(_comp)) {
        assert(_n >= 0);
    }

    void push(int col) {
        assert(cur < r_end);
        while (dq.size() >= 2 && dq[1].second <= cur) dq.pop_front();
        int pos = r_end;
        while (!dq.empty()) {
            int lo = std::max(dq.back().second, cur);
            pos = monotone_split<true>(f, comp, dq.back().first, col, lo, r_end);
            if (pos == lo) dq.pop_back();
            else break;
        }
        if (dq.empty()) dq.emplace_back(col, cur);
        else if (pos < r_end) dq.emplace_back(col, pos);
    }

    int get_argmin() {
        assert(cur < r_end);
        while (dq.size() >= 2 && dq[1].second <= cur) dq.pop_front();
        assert(!dq.empty());
        ++cur;
        return dq.front().first;
    }

    int query(int i) {
        assert(i == cur && cur < r_end);
        push(cur - r0);
        return get_argmin();
    }
};
