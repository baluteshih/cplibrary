#pragma once

#include <algorithm>
#include <cassert>
#include <cmath>
#include <utility>
#include <vector>

class SqrtDecomposition {
    std::vector<int> cut, id;
public:
    explicit SqrtDecomposition(std::vector<int> cuts) : cut(std::move(cuts)) {
        assert(!cut.empty() && cut.front() == 0 && cut.back() >= 0);
        id.reserve(std::size_t(cut.back()) + 1);
        for (int b = 0; b < block_count(); ++b) {
            assert(cut[b] < cut[b + 1]);
            id.resize(cut[b + 1], b);
        }
        id.push_back(block_count()); // id[n] is the one-past-the-end block.
    }
    static SqrtDecomposition uniform(int n, int len) {
        assert(n >= 0 && len > 0);
        std::vector<int> cuts{0};
        while (cuts.back() < n)
            cuts.push_back(cuts.back() + std::min(len, n - cuts.back()));
        return SqrtDecomposition(std::move(cuts));
    }
    // g is the cost of processing a whole block relative to one element.
    static SqrtDecomposition triangular(int n, double g = 1) {
        assert(n >= 0 && g > 0 && std::isfinite(g));
        if (n == 0) return SqrtDecomposition({0});
        // Scale the weights 1, 2, ..., 2, 1 to sum to n and round the boundaries.
        double target = std::round(2 * std::sqrt(n / g)) - 1;
        int m = int(std::clamp(target, 1.0, double(n)));
        long long total = ((m + 1LL) / 2) * ((m + 2LL) / 2), prefix = 0;
        std::vector<int> cuts{0};
        for (int b = 0; b < m; ++b) {
            prefix += std::min(b + 1, m - b);
            int x = int(std::round(double(prefix) * n / double(total)));
            if (x != cuts.back()) cuts.push_back(x);
        }
        return SqrtDecomposition(std::move(cuts));
    }
    int block_count() const { return int(cut.size() - 1); }
    int block_id(int i) const {
        assert(0 <= i && i < cut.back());
        return id[i];
    }
    std::pair<int, int> block_range(int b) const {
        assert(0 <= b && b < block_count());
        return {cut[b], cut[b + 1]};
    }
    // Visit [l, r) from left to right. partial(b, L, R) uses global indices.
    template<class Full, class Partial>
    void work_range(int l, int r, Full &&full, Partial &&partial) const {
        assert(0 <= l && l <= r && r <= cut.back());
        if (l == r) return;
        int a = id[l], b = id[r];
        if (l != cut[a]) {
            partial(a, l, std::min(r, cut[a + 1]));
            if (a == b) return;
            ++a;
        }
        for (; a < b; ++a) full(a);
        if (r != cut[b]) partial(b, cut[b], r);
    }
};
