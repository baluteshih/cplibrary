#pragma once

template<typename T>
struct SubsequenceRange {
    std::vector<T> arr;
    struct Iterator {
        const std::vector<T> &arr;
        std::vector<int> pos;
        std::vector<T> sub;
        bool done = false;
        const std::vector<T>& operator*() const { return sub; }
        Iterator& operator++() {
            int i = pos.empty() ? 0 : pos.back() + 1;
            while (i == int(arr.size()) && !pos.empty()) {
                i = pos.back() + 1;
                pos.pop_back();
                sub.pop_back();
            }
            if (i == int(arr.size())) done = true;
            else {
                pos.push_back(i);
                sub.push_back(arr[i]);
            }
            return *this;
        }
        bool operator!=(std::default_sentinel_t) const { return !done; }
    };
    Iterator begin() const { return {arr, {}, {}}; }
    std::default_sentinel_t end() const { return {}; }
};

template<std::ranges::range R>
auto subsequences(const R &arr) {
    using T = std::ranges::range_value_t<R>;
    return SubsequenceRange<T>{std::vector<T>(std::begin(arr), std::end(arr))};
}
