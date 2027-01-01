#pragma once

#include <algorithm>
#include <bit>
#include <iostream>
#include <string>
#include <vector>

enum class Fault {
    None,
    Linear,
    Unique,
    EraseAll,
    UndoMissing,
    Inclusive,
    OneBased,
    DfsOutput
};

struct Frequencies {
    std::vector<int> bit;

    explicit Frequencies(int n) : bit(n + 1) {}

    void add(int index, int delta) {
        for (int i = index + 1; i < int(bit.size()); i += i & -i) {
            bit[i] += delta;
        }
    }

    int prefix(int length) const {
        int result = 0;
        for (int i = length; i > 0; i -= i & -i) {
            result += bit[i];
        }
        return result;
    }

    // Skip the longest prefix with at most k elements.
    int select(int k) const {
        int index = 0;
        for (int step = int(std::bit_floor(bit.size() - 1)); step; step /= 2) {
            if (index + step < int(bit.size()) && bit[index + step] <= k) {
                index += step;
                k -= bit[index];
            }
        }
        return index;
    }
};

struct Operation {
    std::string type;
    int x = 0;
    int delta = 0;
};

template<Fault mode>
int solve() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int q;
    std::cin >> q;
    std::vector<Operation> ops(q + 1);
    std::vector<std::vector<int>> children(q + 1);
    std::vector<int> keys;
    for (int i = 1; i <= q; ++i) {
        int v;
        auto &op = ops[i];
        std::cin >> v >> op.type >> op.x;
        children[mode == Fault::Linear ? i - 1 : v].push_back(i);
        if (op.type != "KTH") {
            keys.push_back(op.x);
        }
    }
    std::sort(keys.begin(), keys.end());
    keys.erase(std::unique(keys.begin(), keys.end()), keys.end());
    for (auto &op : ops) {
        if (op.type != "KTH") {
            op.x = int(std::lower_bound(keys.begin(), keys.end(), op.x) - keys.begin());
        }
    }

    Frequencies freq(int(keys.size()));
    std::vector<std::string> answers(q + 1);
    auto value = [&](int k) -> std::string {
        if (k < 0 || k >= freq.prefix(int(keys.size()))) {
            return "NONE";
        }
        return std::to_string(keys[freq.select(k)]);
    };

    // A negative event leaves a version and rolls back just its own change.
    std::vector<int> events{0};
    while (!events.empty()) {
        int i = events.back();
        events.pop_back();
        if (i < 0) {
            const auto &op = ops[-i];
            if (mode == Fault::UndoMissing && op.type == "DEL") {
                freq.add(op.x, 1);
            }
            else if (op.delta) {
                freq.add(op.x, -op.delta);
            }
            continue;
        }
        auto &op = ops[i];
        if (op.type == "KTH") {
            answers[i] = value(op.x - int(mode == Fault::OneBased));
        }
        else if (i > 0) {
            int lo = freq.prefix(op.x);
            int hi = freq.prefix(op.x + 1);
            if (op.type == "ADD") {
                op.delta = mode == Fault::Unique && hi > lo ? 0 : 1;
            }
            else if (op.type == "DEL") {
                op.delta = mode == Fault::EraseAll ? lo - hi : -int(hi > lo);
            }
            else {
                int prev = (mode == Fault::Inclusive ? hi : lo) - 1;
                int next = mode == Fault::Inclusive ? lo : hi;
                answers[i] = std::to_string(lo) + " " + std::to_string(hi - lo)
                           + " " + value(prev) + " " + value(next);
            }
            if (op.delta) {
                freq.add(op.x, op.delta);
            }
        }
        if (mode == Fault::DfsOutput && !answers[i].empty()) {
            std::cout << answers[i] << '\n';
        }
        if (i > 0) {
            events.push_back(-i);
        }
        for (auto it = children[i].rbegin(); it != children[i].rend(); ++it) {
            events.push_back(*it);
        }
    }
    if constexpr (mode != Fault::DfsOutput) {
        for (const auto &answer : answers) {
            if (!answer.empty()) {
                std::cout << answer << '\n';
            }
        }
    }
    return 0;
}
