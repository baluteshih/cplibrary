#pragma once

#include "Tree/prufer.hpp"

struct TreeRange {
    int n;
    struct Iterator {
        int n;
        std::vector<int> code;
        bool done = false;
        Tree<> operator*() const { return prufer_decode(code, n); }
        Iterator& operator++() {
            for (int i = int(code.size()) - 1; i >= 0; --i) {
                if (++code[i] < n) return *this;
                code[i] = 0;
            }
            done = true;
            return *this;
        }
        bool operator!=(std::default_sentinel_t) const { return !done; }
    };
    Iterator begin() const { return {n, std::vector<int>(std::max(0, n - 2))}; }
    std::default_sentinel_t end() const { return {}; }
};

// All labeled trees on [0, n) in lexicographic order of their Prüfer codes.
inline TreeRange trees(int n) {
    assert(n >= 1);
    return {n};
}
