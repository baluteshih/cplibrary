#pragma once

#include "Combinatorics/Combination.hpp"
#include "DataStructure/BIT.hpp"
#include "DataStructure/Discretization.hpp"

template<typename T, bool map_cnt = false, typename E = int>
T permutation_rank(const std::vector<E> &vec) {
    if (vec.empty()) return T(0);
    if constexpr (map_cnt) {
        Discretization<E> values(vec.begin(), vec.end());
        values.build();
        std::vector<int> ids;
        ids.reserve(vec.size());
        for (const E &v : vec) ids.push_back(values.idx(v));
        return permutation_rank<T>(ids);
    }
    else {
        assert(vec.size() < static_cast<std::size_t>(T::mod()));
        assert(std::ranges::min(vec) >= 0);
        Combination<T> comb(vec.size() + 1);
        std::vector<int> cnt(static_cast<std::size_t>(std::ranges::max(vec)) + 1);
        for (const E &v : vec) ++cnt[v];
        T dom = 1, res = 0;
        for (int c : cnt) dom *= comb.ifac[c];
        BIT<int> bit(cnt);
        for (int i = 0; i < int(vec.size()); ++i) {
            int v = vec[i];
            res += comb.fac[vec.size() - i - 1] * dom * bit.prefix(v - 1);
            dom *= cnt[v]--;
            bit.modify(v, -1);
        }
        return res;
    }
}
