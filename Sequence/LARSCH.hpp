#pragma once

// source: https://noshi91.hatenablog.com/entry/2023/02/18/005856

// Online O(n) row-optima for lower-triangular totally monotone matrix.
// Supports both:
// - f(r, c): value function, compared by comp (default std::less<> -> leftmost min)
// - select(r, u, v): for u < v, returns true iff v is strictly better than u in row r
// Default (r0 = 1): query(i) for i = 1..n returns leftmost argopt in [0, i).
template<typename F, typename Compare = std::less<>>
struct LARSCH {
    struct Node {
        int r0, step, n, cur = 0, pushed = 0, state = 0;
        std::vector<int> cols;
        Node(int _r0, int _step, int _n) : r0(_r0), step(_step), n(_n) {}
    };
    F f;
    Compare comp;
    std::vector<Node> nodes;

    LARSCH(int _n, F _f, Compare _comp = Compare(), int _r0 = 1)
        : f(std::move(_f)), comp(std::move(_comp)) {
        assert(_n >= 0);
        for (int r0 = _r0, step = 1, rn = _n; rn > 0; rn /= 2) {
            nodes.emplace_back(r0, step, rn);
            if (rn == 1) break;
            r0 += step, step *= 2;
        }
    }

    bool select(int r, int u, int v) {
        if constexpr (std::invocable<F&, int, int, int>) return f(r, u, v);
        else return comp(f(r, v), f(r, u));
    }

    void push_at(int d, int x) {
        auto &nd = nodes[d];
        while (int(nd.cols.size()) > nd.pushed &&
               select(nd.r0 + (nd.cur + int(nd.cols.size()) - 1 - nd.pushed) * nd.step, nd.cols.back(), x))
            nd.cols.pop_back();
        if (nd.cur + int(nd.cols.size()) - nd.pushed < nd.n) nd.cols.push_back(x);
    }

    int get_at(int d) {
        auto &nd = nodes[d];
        assert(nd.cur < nd.n);
        int cur = nd.cur++;
        if (cur % 2 == 0) {
            if (int(nd.cols.size()) > nd.pushed) {
                if (d + 1 < int(nodes.size())) push_at(d + 1, nd.cols[nd.pushed]);
                ++nd.pushed;
            }
            assert(nd.pushed > 0);
            int best = nd.cols[nd.state];
            int b = (cur + 1 == nd.n ? nd.cols[nd.pushed - 1] : get_at(d + 1));
            assert(nd.cols[nd.state] <= b);
            while (nd.cols[nd.state] < b)
                if (select(nd.r0 + cur * nd.step, best, nd.cols[++nd.state]))
                    best = nd.cols[nd.state];
            return best;
        }
        if (int(nd.cols.size()) > nd.pushed) {
            if (d + 1 < int(nodes.size())) push_at(d + 1, nd.cols[nd.pushed]);
            if (select(nd.r0 + cur * nd.step, nd.cols[nd.state], nd.cols[nd.pushed]))
                nd.state = nd.pushed;
            ++nd.pushed;
        }
        assert(nd.pushed > 0);
        return nd.cols[nd.state];
    }

    // Standard 1D/1D DP: call sequentially with i = r0, r0 + 1, ..., r0 + n - 1
    int query(int i) {
        assert(!nodes.empty() && i == nodes[0].r0 + nodes[0].cur);
        push_at(0, nodes[0].cur);
        return get_at(0);
    }

    // Manual mode: push columns in strictly increasing order, then query rows
    void push(int col) {
        assert(!nodes.empty());
        push_at(0, col);
    }
    int get_argmin() {
        assert(!nodes.empty());
        return get_at(0);
    }
};
