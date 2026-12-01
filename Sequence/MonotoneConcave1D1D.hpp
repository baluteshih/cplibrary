#pragma once

#include "Sequence/monotone_split.hpp"

// Online 1D/1D DP with non-increasing optimal decision (Concave Min / Convex Max).
// Supports:
// - f(r, c): value function, compared by comp (default std::less<> -> leftmost min)
// - select(r, u, v): for u < v, returns true iff v is strictly better than u in row r
// - find_split(u, v, l, r): smallest x in [l, r) where u is better than or equal to v, else r
template<typename F, typename Compare = std::less<>>
struct MonotoneConcave1D1D {
    int r0, cur, r_end;
    F f;
    Compare comp;
    std::vector<std::pair<int, int>> stk; // {col, expire_row}, strictly decreasing expire_row

    MonotoneConcave1D1D(int _n, F _f, Compare _comp = Compare(), int _r0 = 1)
        : r0(_r0), cur(_r0), r_end(_r0 + _n), f(std::move(_f)), comp(std::move(_comp)) {
        assert(_n >= 0);
    }

    void push(int col) {
        assert(cur < r_end);
        while (stk.size() >= 2 && stk.back().second <= cur) stk.pop_back();
        int lo = cur;
        while (!stk.empty()) {
            int r = stk.back().second;
            int t = monotone_split<false>(f, comp, stk.back().first, col, lo, r);
            if (t == cur) return;
            if (t == r) lo = r, stk.pop_back();
            else { stk.emplace_back(col, t); return; }
        }
        stk.emplace_back(col, r_end);
    }

    int get_argmin() {
        assert(cur < r_end);
        while (stk.size() >= 2 && stk.back().second <= cur) stk.pop_back();
        assert(!stk.empty());
        ++cur;
        return stk.back().first;
    }

    int query(int i) {
        assert(i == cur && cur < r_end);
        push(cur - r0);
        return get_argmin();
    }
};
