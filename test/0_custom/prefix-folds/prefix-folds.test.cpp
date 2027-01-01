#define PROBLEM "prefix-folds"
#include "assumption.hpp"

#include "DataStructure/Treap.hpp"

struct Value {
    int sz = 0, first = 0, last = 0, mx = std::numeric_limits<int>::lowest();
    bool inc = true, dec = true;

    int size() const { return sz; }
    Value operator+(const Value &rhs) const {
        if (!sz) return rhs;
        if (!rhs.sz) return *this;
        return {sz + rhs.sz, first, rhs.last, std::max(mx, rhs.mx),
                inc && rhs.inc && last < rhs.first,
                dec && rhs.dec && last > rhs.first};
    }
    void reverse() {
        std::swap(first, last);
        std::swap(inc, dec);
    }
};

using Tree = Treap<int, Value, void, true>;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    Tree tree;
    for (int i = 0; i < n; ++i) {
        int x;
        std::cin >> x;
        tree.push_back(x, Value{1, x, x, x});
    }
    while (q--) {
        std::string op;
        int l, r;
        std::cin >> op >> l >> r;
        auto [left, right] = tree.split_range(l, r);
        if (op == "FOLD") {
            int x;
            std::cin >> x;
            auto prefix = tree.split_value([&](const Value &v) { return v.mx <= x; });
            std::cout << prefix.size() << '\n';
            prefix.reverse();
            tree.right_merge(prefix);
        }
        else {
            int len = tree.prefix_product_cond([](const Value &v) { return v.inc; }).size();
            std::cout << len << ' ' << tree.kth(len - 1)->key << '\n';
        }
        tree.left_merge(left).right_merge(right);
    }
    tree.destruct();
}
