#pragma once

#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

enum class Fault {
    None,
    Strict,
    Filter,
    MoveOnly,
    ReverseOnly,
    Stale,
    NonStrict,
    NoJoin
};

template<Fault mode>
class Sequence {
    static bool ordered(int a, int b) {
        return mode == Fault::NonStrict ? a <= b : a < b;
    }

    struct Block {
        std::vector<int> raw;
        int maximum;
        bool reversed = false;
        bool increasing = true;
        bool decreasing = true;

        explicit Block(std::vector<int> values) : raw(std::move(values)), maximum(raw.front()) {
            for (int i = 1; i < size(); ++i) {
                maximum = std::max(maximum, raw[i]);
                increasing &= ordered(raw[i - 1], raw[i]);
                decreasing &= ordered(raw[i], raw[i - 1]);
            }
        }

        int size() const {
            return int(raw.size());
        }

        int at(int i) const {
            return raw[reversed ? size() - 1 - i : i];
        }

        void reverse() {
            reversed = !reversed;
            if constexpr (mode != Fault::Stale) {
                std::swap(increasing, decreasing);
            }
        }
    };

    const int width;
    std::vector<Block> blocks;
    int steps = 0;

    void build(const std::vector<int> &values) {
        blocks.clear();
        for (int i = 0; i < int(values.size()); i += width) {
            int j = std::min(i + width, int(values.size()));
            blocks.emplace_back(std::vector<int>(values.begin() + i, values.begin() + j));
        }
    }

    int cut(int p) {
        int i = 0;
        while (p > 0 && p >= blocks[i].size()) {
            p -= blocks[i].size();
            ++i;
        }
        if (p == 0) {
            return i;
        }
        std::vector<int> left, right;
        for (int j = 0; j < blocks[i].size(); ++j) {
            (j < p ? left : right).push_back(blocks[i].at(j));
        }
        blocks[i] = Block(std::move(left));
        blocks.emplace(blocks.begin() + i + 1, std::move(right));
        return i + 1;
    }

    int prefix(int first, int last, int x) const {
        auto fits = [x](int y) {
            return mode == Fault::Strict ? y < x : y <= x;
        };
        int count = 0;
        for (int i = first; i < last; ++i) {
            const Block &block = blocks[i];
            if (fits(block.maximum)) {
                count += block.size();
                continue;
            }
            for (int j = 0; j < block.size(); ++j) {
                if (fits(block.at(j))) {
                    ++count;
                }
                else if (mode != Fault::Filter) {
                    break;
                }
            }
            break;
        }
        return count;
    }

public:
    explicit Sequence(const std::vector<int> &values) : width(int(std::ceil(std::sqrt(values.size())))) {
        build(values);
    }

    void rebuildIfNeeded() {
        // Each operation creates at most three new block boundaries.
        if (++steps > width) {
            steps = 1;
            std::vector<int> values;
            for (const Block &block : blocks) {
                for (int j = 0; j < block.size(); ++j) {
                    values.push_back(block.at(j));
                }
            }
            build(values);
        }
    }

    int fold(int l, int r, int x) {
        int first = cut(l);
        int last = cut(r);
        int count = prefix(first, last, x);
        int mid = cut(l + count);
        last = cut(r);
        if constexpr (mode != Fault::MoveOnly) {
            std::reverse(blocks.begin() + first, blocks.begin() + mid);
            for (int i = first; i < mid; ++i) {
                blocks[i].reverse();
            }
        }
        if constexpr (mode != Fault::ReverseOnly) {
            std::rotate(blocks.begin() + first, blocks.begin() + mid, blocks.begin() + last);
        }
        return count;
    }

    std::pair<int, int> run(int l, int r) {
        int first = cut(l);
        int last = cut(r);
        int length = 0;
        int prev = 0;
        for (int i = first; i < last; ++i) {
            const Block &block = blocks[i];
            if (mode != Fault::NoJoin && length && !ordered(prev, block.at(0))) {
                break;
            }
            if (block.increasing) {
                length += block.size();
                prev = block.at(block.size() - 1);
                continue;
            }
            for (int j = 0; j < block.size(); ++j) {
                if (j > 0 && !ordered(prev, block.at(j))) {
                    return {length, prev};
                }
                ++length;
                prev = block.at(j);
            }
        }
        return {length, prev};
    }
};

template<Fault mode>
int solve() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (int &x : a) {
        std::cin >> x;
    }
    Sequence<mode> seq(a);
    while (q--) {
        std::string type;
        int l, r;
        std::cin >> type >> l >> r;
        seq.rebuildIfNeeded();
        if (type == "FOLD") {
            int x;
            std::cin >> x;
            std::cout << seq.fold(l, r, x) << '\n';
        }
        else {
            auto [length, last] = seq.run(l, r);
            std::cout << length << ' ' << last << '\n';
        }
    }
    return 0;
}
