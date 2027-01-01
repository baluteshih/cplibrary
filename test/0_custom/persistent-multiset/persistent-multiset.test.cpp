#define PROBLEM "persistent-multiset"
#include "assumption.hpp"

#include "DataStructure/Treap.hpp"

using Tree = Treap<int, size_v, void, false, DefaultAllocator, true>;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q;
    std::cin >> q;
    std::vector<Tree> versions(q + 1);
    for (int i = 1; i <= q; ++i) {
        int v, x;
        std::string op;
        std::cin >> v >> op >> x;
        auto &tree = versions[i];
        tree = versions[v];
        if (op == "ADD") {
            auto left = tree.split_key_lt(x);
            left.push_back(x, 1);
            tree.left_merge(left);
        }
        else if (op == "DEL") {
            auto left = tree.split_key_leq(x);
            if (!left.empty() && left.rbegin()->key == x) {
                left = left.split_size(left.size() - 1);
            }
            tree.left_merge(left);
        }
        else if (op == "KTH") {
            if (x < tree.size()) std::cout << tree.kth(x)->key << '\n';
            else std::cout << "NONE\n";
        }
        else {
            int less = tree.prefix_product_key_lt(x).size();
            int equal = tree.prefix_product_key_leq(x).size() - less;
            std::cout << less << ' ' << equal << ' ';
            if (less) std::cout << tree.kth(less - 1)->key << ' ';
            else std::cout << "NONE ";
            auto next = tree.upper_bound(x);
            if (next != tree.end()) std::cout << next->key << '\n';
            else std::cout << "NONE\n";
        }
    }
}
