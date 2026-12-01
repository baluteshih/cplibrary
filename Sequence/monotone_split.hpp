#pragma once

// Given u < v and half-open [l, r) (l < r), finds the smallest x in [l, r)
// where the takeover occurs, or returns r if none.
// - QueueMode = true  (Convex Min / Concave Max): takeover = v is strictly better than u
// - QueueMode = false (Concave Min / Convex Max): takeover = u is better than or equal to v
template<bool QueueMode, typename F, typename Compare = std::less<>>
int monotone_split(F &f, Compare &comp, int u, int v, int l, int r) {
    assert(l < r);
    if constexpr (std::invocable<F&, int, int, int, int>) {
        int res = f(u, v, l, r);
        assert(l <= res && res <= r);
        return res;
    } else {
        auto cond = [&](int x) -> bool {
            bool v_better;
            if constexpr (std::invocable<F&, int, int, int>) v_better = f(x, u, v);
            else v_better = comp(f(x, v), f(x, u));
            return QueueMode ? v_better : !v_better;
        };
        if (cond(l)) return l;
        if (l + 1 == r || !cond(r - 1)) return r;
        int lo = l + 1, hi = r - 1;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (cond(mid)) hi = mid;
            else lo = mid + 1;
        }
        return lo;
    }
}
