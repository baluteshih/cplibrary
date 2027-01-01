#define PROBLEM "persistent-sequence"
#include "assumption.hpp"

#include "DataStructure/Treap.hpp"

struct Tag {
    long long a = 1, b = 0;

    Tag& operator+=(const Tag &rhs) {
        b = rhs.a * b + rhs.b;
        a *= rhs.a;
        return *this;
    }
    bool operator==(const Tag&) const = default;
};

struct Value {
    int sz = 0;
    long long sum = 0, weighted = 0;

    int size() const { return sz; }
    Value operator+(const Value &rhs) const {
        return {sz + rhs.sz, sum + rhs.sum, weighted + rhs.weighted + sz * rhs.sum};
    }
    Value& operator+=(const Tag &tag) {
        sum = tag.a * sum + tag.b * sz;
        weighted = tag.a * weighted + tag.b * sz * (sz + 1) / 2;
        return *this;
    }
    void reverse() {
        weighted = (sz + 1) * sum - weighted;
    }
};

using Tree = Treap<void, Value, Tag, true, DefaultAllocator, true, true>;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q;
    std::cin >> q;
    std::vector<Tree> versions(q + 1);
    for (int i = 1; i <= q; ++i) {
        int v, l;
        std::string op;
        std::cin >> v >> op >> l;
        auto &tree = versions[i];
        tree = versions[v];
        if (op == "INS") {
            int x;
            std::cin >> x;
            auto left = tree.split_size(l);
            left.push_back(Value{1, x, x});
            tree.left_merge(left);
        }
        else if (op == "DEL") {
            auto left = tree.split_size(l);
            tree.split_size(1);
            tree.left_merge(left);
        }
        else {
            int r;
            std::cin >> r;
            if (op == "REV") {
                tree.range_reverse(l, r);
            }
            else if (op == "REFLECT") {
                int b;
                std::cin >> b;
                tree.range_transform(l, r, Tag{-1, b});
            }
            else {
                auto value = tree.range_prod(l, r);
                std::cout << value.sum << ' ' << value.weighted << '\n';
            }
        }
    }
}
