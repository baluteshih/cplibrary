---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/1_library_checker/data_structure/range_add_range_min_sqrt.test.cpp
    title: test/1_library_checker/data_structure/range_add_range_min_sqrt.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"DataStructure/SqrtDecomposition.hpp\"\n\n#include <algorithm>\n\
    #include <cassert>\n#include <cmath>\n#include <utility>\n#include <vector>\n\n\
    class SqrtDecomposition {\n    std::vector<int> cut, id;\npublic:\n    explicit\
    \ SqrtDecomposition(std::vector<int> cuts) : cut(std::move(cuts)) {\n        assert(!cut.empty()\
    \ && cut.front() == 0 && cut.back() >= 0);\n        id.reserve(std::size_t(cut.back())\
    \ + 1);\n        for (int b = 0; b < block_count(); ++b) {\n            assert(cut[b]\
    \ < cut[b + 1]);\n            id.resize(cut[b + 1], b);\n        }\n        id.push_back(block_count());\
    \ // id[n] is the one-past-the-end block.\n    }\n    static SqrtDecomposition\
    \ uniform(int n, int len) {\n        assert(n >= 0 && len > 0);\n        std::vector<int>\
    \ cuts{0};\n        while (cuts.back() < n)\n            cuts.push_back(cuts.back()\
    \ + std::min(len, n - cuts.back()));\n        return SqrtDecomposition(std::move(cuts));\n\
    \    }\n    // g is the cost of processing a whole block relative to one element.\n\
    \    static SqrtDecomposition triangular(int n, double g = 1) {\n        assert(n\
    \ >= 0 && g > 0 && std::isfinite(g));\n        if (n == 0) return SqrtDecomposition({0});\n\
    \        // Scale the weights 1, 2, ..., 2, 1 to sum to n and round the boundaries.\n\
    \        double target = std::round(2 * std::sqrt(n / g)) - 1;\n        int m\
    \ = int(std::clamp(target, 1.0, double(n)));\n        long long total = ((m +\
    \ 1LL) / 2) * ((m + 2LL) / 2), prefix = 0;\n        std::vector<int> cuts{0};\n\
    \        for (int b = 0; b < m; ++b) {\n            prefix += std::min(b + 1,\
    \ m - b);\n            int x = int(std::round(double(prefix) * n / double(total)));\n\
    \            if (x != cuts.back()) cuts.push_back(x);\n        }\n        return\
    \ SqrtDecomposition(std::move(cuts));\n    }\n    int block_count() const { return\
    \ int(cut.size() - 1); }\n    int block_id(int i) const {\n        assert(0 <=\
    \ i && i < cut.back());\n        return id[i];\n    }\n    std::pair<int, int>\
    \ block_range(int b) const {\n        assert(0 <= b && b < block_count());\n \
    \       return {cut[b], cut[b + 1]};\n    }\n    // Visit [l, r) from left to\
    \ right. partial(b, L, R) uses global indices.\n    template<class Full, class\
    \ Partial>\n    void work_range(int l, int r, Full &&full, Partial &&partial)\
    \ const {\n        assert(0 <= l && l <= r && r <= cut.back());\n        if (l\
    \ == r) return;\n        int a = id[l], b = id[r];\n        if (l != cut[a]) {\n\
    \            partial(a, l, std::min(r, cut[a + 1]));\n            if (a == b)\
    \ return;\n            ++a;\n        }\n        for (; a < b; ++a) full(a);\n\
    \        if (r != cut[b]) partial(b, cut[b], r);\n    }\n};\n"
  code: "#pragma once\n\n#include <algorithm>\n#include <cassert>\n#include <cmath>\n\
    #include <utility>\n#include <vector>\n\nclass SqrtDecomposition {\n    std::vector<int>\
    \ cut, id;\npublic:\n    explicit SqrtDecomposition(std::vector<int> cuts) : cut(std::move(cuts))\
    \ {\n        assert(!cut.empty() && cut.front() == 0 && cut.back() >= 0);\n  \
    \      id.reserve(std::size_t(cut.back()) + 1);\n        for (int b = 0; b < block_count();\
    \ ++b) {\n            assert(cut[b] < cut[b + 1]);\n            id.resize(cut[b\
    \ + 1], b);\n        }\n        id.push_back(block_count()); // id[n] is the one-past-the-end\
    \ block.\n    }\n    static SqrtDecomposition uniform(int n, int len) {\n    \
    \    assert(n >= 0 && len > 0);\n        std::vector<int> cuts{0};\n        while\
    \ (cuts.back() < n)\n            cuts.push_back(cuts.back() + std::min(len, n\
    \ - cuts.back()));\n        return SqrtDecomposition(std::move(cuts));\n    }\n\
    \    // g is the cost of processing a whole block relative to one element.\n \
    \   static SqrtDecomposition triangular(int n, double g = 1) {\n        assert(n\
    \ >= 0 && g > 0 && std::isfinite(g));\n        if (n == 0) return SqrtDecomposition({0});\n\
    \        // Scale the weights 1, 2, ..., 2, 1 to sum to n and round the boundaries.\n\
    \        double target = std::round(2 * std::sqrt(n / g)) - 1;\n        int m\
    \ = int(std::clamp(target, 1.0, double(n)));\n        long long total = ((m +\
    \ 1LL) / 2) * ((m + 2LL) / 2), prefix = 0;\n        std::vector<int> cuts{0};\n\
    \        for (int b = 0; b < m; ++b) {\n            prefix += std::min(b + 1,\
    \ m - b);\n            int x = int(std::round(double(prefix) * n / double(total)));\n\
    \            if (x != cuts.back()) cuts.push_back(x);\n        }\n        return\
    \ SqrtDecomposition(std::move(cuts));\n    }\n    int block_count() const { return\
    \ int(cut.size() - 1); }\n    int block_id(int i) const {\n        assert(0 <=\
    \ i && i < cut.back());\n        return id[i];\n    }\n    std::pair<int, int>\
    \ block_range(int b) const {\n        assert(0 <= b && b < block_count());\n \
    \       return {cut[b], cut[b + 1]};\n    }\n    // Visit [l, r) from left to\
    \ right. partial(b, L, R) uses global indices.\n    template<class Full, class\
    \ Partial>\n    void work_range(int l, int r, Full &&full, Partial &&partial)\
    \ const {\n        assert(0 <= l && l <= r && r <= cut.back());\n        if (l\
    \ == r) return;\n        int a = id[l], b = id[r];\n        if (l != cut[a]) {\n\
    \            partial(a, l, std::min(r, cut[a + 1]));\n            if (a == b)\
    \ return;\n            ++a;\n        }\n        for (; a < b; ++a) full(a);\n\
    \        if (r != cut[b]) partial(b, cut[b], r);\n    }\n};\n"
  dependsOn: []
  isVerificationFile: false
  path: DataStructure/SqrtDecomposition.hpp
  requiredBy: []
  timestamp: '2027-01-01 21:46:25+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/1_library_checker/data_structure/range_add_range_min_sqrt.test.cpp
documentation_of: DataStructure/SqrtDecomposition.hpp
layout: document
title: Square Root Decomposition
---

`SqrtDecomposition` splits a range into whole blocks and at most two partial blocks. It stores the block boundaries and the block ID of each position. The caller maintains the array and any per-block data, such as sorted values or lazy tags.

Array indices and block IDs are $0$-based. All ranges are half-open.

## Construction

```cpp
explicit SqrtDecomposition(std::vector<int> cuts);
static SqrtDecomposition uniform(int n, int len);
static SqrtDecomposition triangular(int n, double g = 1);
```

All three forms take $O(n)$ time and space for an array of length $n \ge 0$.

* **Custom boundaries.** `cuts` must start at `0` and be strictly increasing. Its last element is `n`. Block `b` covers `[cuts[b], cuts[b + 1])`. Use `{0}` for an empty array.
* **Uniform blocks.** `uniform(n, len)` uses blocks of length `len > 0`. The last block may be shorter.
* **Triangular blocks.** `triangular(n, g)` uses shorter blocks near the ends and longer ones near the middle. The positive, finite parameter `g` estimates the cost of processing one whole block relative to scanning one element.

The triangular layout follows [SQRT decomposition, slightly faster](https://codeforces.com/blog/entry/158794). It targets about $2\sqrt{n/g}$ blocks. For $m$ candidate blocks, block $b$ has weight $\min(b+1,m-b)$. The construction scales the cumulative weights so the last boundary equals $n$, then rounds the boundaries and removes duplicates. Increasing `g` generally gives fewer, larger blocks.

```cpp
SqrtDecomposition custom({0, 3, 5, 9});      // lengths 3, 2, 4
auto fixed = SqrtDecomposition::uniform(9, 4); // lengths 4, 4, 1
auto sq = SqrtDecomposition::triangular(16);   // lengths 1, 2, 3, 4, 3, 2, 1
```

---

## Block lookup

```cpp
int block_count() const;
int block_id(int i) const;
std::pair<int, int> block_range(int b) const;
```

Each operation takes $O(1)$ time.

* `block_count()` returns the number of blocks, or zero for an empty array.
* `block_id(i)` returns the block containing position `i`, where `0 <= i < n`.
* `block_range(b)` returns the endpoints `{l, r}` of block `b`, where `0 <= b < block_count()`.

---

## work_range

```cpp
template<class Full, class Partial>
void work_range(int l, int r, Full &&full, Partial &&partial) const;
```

Requires `0 <= l <= r <= n`. Visits each block intersecting `[l, r)` exactly once, from left to right. An empty range makes no calls.

* `full(b)` handles a completely covered block, including a block that starts at `l` or ends at `r`.
* `partial(b, L, R)` handles a nonempty proper subrange of block `b`. The endpoints `L` and `R` are **global array indices**. This callback runs at most twice, so an update can rebuild each affected partial block once.

For `SqrtDecomposition::triangular(16)`, a call to `work_range(2, 12, full, partial)` visits the following pieces in order.

```cpp
partial(1, 2, 3);   // [2, 3)
full(2);            // [3, 6)
full(3);            // [6, 10)
partial(4, 10, 12); // [10, 12)
```

The traversal takes $O(k+1)$ time excluding callback costs and $O(1)$ extra space, where $k$ is the number of whole blocks visited.

---

## Example Usage

### Range addition and counting values below a threshold

For each position `i` in block `b`, the current value is `a[i] + lazy[b]`. Each `sorted[b]` stores the raw values of `a` in sorted order. Adding to a whole block changes only its lazy tag. A partial update changes the raw values and rebuilds the sorted copy, leaving the tag in place.

```cpp
#include <algorithm>
#include <iostream>
#include <vector>
#include "DataStructure/SqrtDecomposition.hpp"

int main() {
    std::vector<long long> a{3, 1, 4, 1, 5, 9, 2, 6, 5};
    auto sq = SqrtDecomposition::triangular(int(a.size()));
    std::vector<long long> lazy(sq.block_count());
    std::vector<std::vector<long long>> sorted(sq.block_count());

    auto rebuild = [&](int b) {
        auto [l, r] = sq.block_range(b);
        sorted[b].assign(a.begin() + l, a.begin() + r);
        std::ranges::sort(sorted[b]);
    };
    for (int b = 0; b < sq.block_count(); ++b) rebuild(b);

    auto add = [&](int l, int r, long long x) {
        sq.work_range(l, r,
            [&](int b) { lazy[b] += x; },
            [&](int b, int L, int R) {
                for (int i = L; i < R; ++i) a[i] += x;
                rebuild(b);
            });
    };
    auto count_less = [&](int l, int r, long long x) {
        int ans = 0;
        sq.work_range(l, r,
            [&](int b) {
                const auto &v = sorted[b];
                ans += int(std::ranges::lower_bound(v, x - lazy[b]) - v.begin());
            },
            [&](int b, int L, int R) {
                for (int i = L; i < R; ++i) ans += a[i] + lazy[b] < x;
            });
        return ans;
    };

    add(2, 7, 3); // The array is now {3, 1, 7, 4, 8, 12, 5, 6, 5}.
    std::cout << count_less(1, 8, 6) << '\n'; // 3
    std::cout << count_less(3, 5, 6) << '\n'; // 1
}
```

For maximum block length $B$ and $k$ whole blocks in the range, `add` takes $O(k+B\log(B+1))$ time and `count_less` takes $O(k\log(B+1)+B)$ time. All intermediate values, including `x - lazy[b]`, must fit in `long long`.
