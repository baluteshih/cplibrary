#pragma once

#include "Tree/Tree.hpp"

namespace prufer_detail {
    // Only the neighbor of the removed leaf can become a leaf below ptr.
    inline int remove_leaves(std::vector<int> &deg, const auto &neighbor) {
        int n = deg.size(), ptr = 0;
        while (deg[ptr] != 1) ++ptr;
        int leaf = ptr;
        for (int i = 0; i < n - 2; ++i) {
            int v = neighbor(leaf, i);
            deg[leaf] = 0;
            if (--deg[v] == 1 && v < ptr) leaf = v;
            else {
                do ++ptr; while (deg[ptr] != 1);
                leaf = ptr;
            }
        }
        return leaf;
    }
}

template<typename Edge, typename Vertex>
std::vector<int> prufer_encode(const Tree<Edge, Vertex> &tree) {
    int n = tree.n();
    assert(n >= 1 && tree.m() == n - 1);
    if (n <= 2) return {};
    auto deg = tree.in_degree();
    std::vector<int> code(n - 2);
    prufer_detail::remove_leaves(deg, [&](int u, int i) {
        for (auto [v, eid] : tree[u])
            if (deg[v]) return code[i] = v;
        assert(false);
        return -1;
    });
    return code;
}

inline Tree<> prufer_decode(const std::vector<int> &code, int n = -1) {
    if (n == -1) n = int(code.size()) + 2;
    assert(n >= 1 && int(code.size()) == std::max(0, n - 2));
    Tree<> tree(n);
    if (n == 1) return tree;
    std::vector<int> deg(n, 1);
    for (int v : code) {
        assert(0 <= v && v < n);
        ++deg[v];
    }
    int leaf = prufer_detail::remove_leaves(deg, [&](int u, int i) {
        tree.add_edge(u, code[i]);
        return code[i];
    });
    tree.add_edge(leaf, n - 1);
    return tree;
}
