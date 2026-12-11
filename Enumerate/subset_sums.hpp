#pragma once

template<typename SumT = void, typename T>
auto subset_sums(const std::vector<T> &arr) {
    using S = std::conditional_t<std::is_void_v<SumT>, T, SumT>;
    std::vector<S> res;
    assert(arr.size() < std::numeric_limits<std::size_t>::digits);
    res.reserve(std::size_t(1) << arr.size());
    auto dfs = [&](auto &self, int u, const S &sum) -> void {
        if (u == int(arr.size())) return res.push_back(sum);
        self(self, u + 1, sum + S(arr[u]));
        self(self, u + 1, sum);
    };
    dfs(dfs, 0, S());
    return res;
}
