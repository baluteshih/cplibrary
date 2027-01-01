#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

enum class Fault {
    None,
    Alias,
    ReverseSum,
    Compose,
    NoShift,
    Global,
    Stale,
    Narrow
};

using Int = long long;

struct Block {
    std::vector<Int> raw;
    int sign = 1;
    Int offset = 0;
    bool reversed = false;
    Int total = 0;
    Int forward = 0;
    Int backward = 0;

    explicit Block(std::vector<Int> data) : raw(std::move(data)) {
        Int suffix = 0;
        for (int i = 0; i < size(); ++i) {
            total += raw[i];
            suffix += raw[size() - i - 1];
            backward += total;
            forward += suffix;
        }
    }

    int size() const {
        return int(raw.size());
    }

    Int at(int i) const {
        return sign * raw[reversed ? size() - 1 - i : i] + offset;
    }

    template<Fault mode>
    void flip() {
        reversed = !reversed;
        if constexpr (mode != Fault::ReverseSum) {
            std::swap(forward, backward);
        }
    }

    template<Fault mode>
    void reflect(Int b) {
        const Int n = size();
        const Int shift = b * n * (n + 1) / 2;
        total = b * n - total;
        forward = shift - forward;
        backward = shift - backward;
        if constexpr (mode != Fault::Stale) {
            offset = mode == Fault::Compose ? sign * b + offset : b - offset;
            sign = -sign;
        }
    }
};

struct Operation {
    std::string type;
    int l = 0;
    int r = 0;
    Int x = 0;
    Int sum = 0;
    Int weight = 0;
};

template<Fault mode>
class Sequence {
    const int width;
    int steps = 0;
    std::vector<Block> blocks;

    void rebuild() {
        std::vector<Int> values;
        for (const Block &block : blocks) {
            for (int i = 0; i < block.size(); ++i) {
                values.push_back(block.at(i));
            }
        }
        blocks.clear();
        for (int i = 0; i < int(values.size()); i += width) {
            int j = std::min(i + width, int(values.size()));
            blocks.emplace_back(std::vector<Int>(values.begin() + i, values.begin() + j));
        }
    }

    // Make p a block boundary and return the block index immediately to its right.
    int cut(int p) {
        int i = 0;
        while (p > 0 && p >= blocks[i].size()) {
            p -= blocks[i].size();
            ++i;
        }
        if (p == 0) {
            return i;
        }
        const Block &block = blocks[i];
        std::vector<Int> left, right;
        for (int j = 0; j < block.size(); ++j) {
            (j < p ? left : right).push_back(block.at(j));
        }
        blocks[i] = Block(std::move(left));
        blocks.emplace(blocks.begin() + i + 1, std::move(right));
        return i + 1;
    }

public:
    explicit Sequence(int q) : width(int(std::ceil(std::sqrt(q)))) {}

    void apply(Operation &op, bool undo) {
        if (++steps == width) {
            rebuild();
            steps = 0;
        }
        if (op.type == "INS" || op.type == "DEL") {
            int at = cut(op.l);
            if ((op.type == "INS") != undo) {
                blocks.emplace(blocks.begin() + at, std::vector<Int>{op.x});
            }
            else {
                cut(op.l + 1);
                op.x = blocks[at].total;
                blocks.erase(blocks.begin() + at);
            }
            return;
        }
        int first = cut(op.l);
        int last = cut(op.r);
        if (op.type == "REV") {
            std::reverse(blocks.begin() + first, blocks.begin() + last);
            for (int i = first; i < last; ++i) {
                blocks[i].flip<mode>();
            }
        }
        else if (op.type == "REFLECT") {
            if (mode != Fault::Alias || !undo) {
                for (int i = first; i < last; ++i) {
                    blocks[i].reflect<mode>(op.x);
                }
            }
        }
        else {
            // The sum of all suffix sums is the left-to-right weighted sum.
            for (int i = last - 1; i >= first; --i) {
                op.weight += blocks[i].forward;
                if constexpr (mode != Fault::NoShift) {
                    op.weight += op.sum * blocks[i].size();
                }
                op.sum += blocks[i].total;
            }
            if constexpr (mode == Fault::Global) {
                op.weight += op.sum * op.l;
            }
            if constexpr (mode == Fault::Narrow) {
                op.weight = static_cast<std::int32_t>(op.weight);
            }
        }
    }
};

template<Fault mode>
int solve() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int q;
    std::cin >> q;
    std::vector<Operation> ops(q + 1);
    std::vector<std::vector<int>> children(q + 1);
    for (int i = 1; i <= q; ++i) {
        int v;
        auto &op = ops[i];
        std::cin >> v >> op.type >> op.l;
        if (op.type != "INS" && op.type != "DEL") {
            std::cin >> op.r;
        }
        if (op.type == "INS" || op.type == "REFLECT") {
            std::cin >> op.x;
        }
        children[v].push_back(i);
    }
    Sequence<mode> seq(q);
    std::vector<int> events{0};
    while (!events.empty()) {
        int i = events.back();
        events.pop_back();
        if (i < 0) {
            seq.apply(ops[-i], true);
            continue;
        }
        if (i > 0) {
            seq.apply(ops[i], false);
            if (ops[i].type != "ASK") {
                events.push_back(-i);
            }
        }
        for (auto it = children[i].rbegin(); it != children[i].rend(); ++it) {
            events.push_back(*it);
        }
    }
    for (const auto &op : ops) {
        if (op.type == "ASK") {
            std::cout << op.sum << ' ' << op.weight << '\n';
        }
    }
    return 0;
}
