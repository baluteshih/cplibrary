---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Algebra/Monoid/concept.hpp
    title: Algebra/Monoid/concept.hpp
  - icon: ':heavy_check_mark:'
    path: Algebra/ValidOperation.hpp
    title: Algebra/ValidOperation.hpp
  - icon: ':heavy_check_mark:'
    path: DataStructure/Doubling.hpp
    title: Doubling
  - icon: ':heavy_check_mark:'
    path: Graph/UnifiedWeight.hpp
    title: Graph/UnifiedWeight.hpp
  - icon: ':heavy_check_mark:'
    path: Graph/base.hpp
    title: Graph/base.hpp
  - icon: ':heavy_check_mark:'
    path: Tree/Tree.hpp
    title: Tree/Tree.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/1_library_checker/tree/jump_on_tree.test.cpp
    title: test/1_library_checker/tree/jump_on_tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/1_library_checker/tree/lca.test.cpp
    title: test/1_library_checker/tree/lca.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Tree/TreeTools.hpp\"\n\n#line 2 \"Tree/Tree.hpp\"\n\n#line\
    \ 2 \"Graph/base.hpp\"\n\ntemplate<typename W>\nstruct edge_data {\n    int from,\
    \ to;\n    W weight;\n    edge_data() = default;\n    edge_data(int u, int v,\
    \ const W &w) : from(u), to(v), weight(w) {}\n};\ntemplate<>\nstruct edge_data<void>\
    \ { \n    int from, to; \n    edge_data() = default;\n    edge_data(int u, int\
    \ v) : from(u), to(v) {}\n};\n\ntemplate<bool directed = true, typename Edge =\
    \ void, typename Vertex = void>\nclass Graph {\npublic:\n    static constexpr\
    \ bool is_directed = directed;\n    static constexpr bool hasEdgeWeight = !std::is_same_v<Edge,\
    \ void>;\n    static constexpr bool hasVertexWeight = !std::is_same_v<Vertex,\
    \ void>;\n    static constexpr bool hasEdgeWeightReverse = requires(Edge v) {\
    \ v.reverse(); };\n    using edge_value_type = Edge;\n    using vertex_value_type\
    \ = Vertex;\n    struct Empty {};\n    struct edge_v : public edge_data<Edge>\
    \ {\n        using edge_data<Edge>::edge_data;\n        template <typename OtherEdge>\n\
    \        edge_v(const OtherEdge &other) requires(hasEdgeWeight && requires(OtherEdge\
    \ o) { o.weight; })\n            : edge_data<Edge>(other.from, other.to, other.weight)\
    \ {}\n        template <typename OtherEdge>\n        edge_v(const OtherEdge &other)\
    \ requires(!hasEdgeWeight || !requires(OtherEdge o) { o.weight; })\n         \
    \   : edge_data<Edge>(other.from, other.to) {}\n        edge_v reversed() const\
    \ {\n            edge_v res(*this);\n            std::swap(res.from, res.to);\n\
    \            if constexpr (hasEdgeWeightReverse) res.weight.reverse();\n     \
    \       return res;\n        }\n        friend std::ostream& operator<<(std::ostream&\
    \ os, const edge_v &v) {\n            os << \"(\" << v.from << \"->\" << v.to;\n\
    \            if constexpr (hasEdgeWeight) os << \", \" << v.weight;\n        \
    \    os << \")\";\n            return os;\n        }\n    };\n    std::vector<std::vector<std::pair<int,\
    \ int>>> G;\n    std::vector<edge_v> edges;\n    [[no_unique_address]] std::conditional_t<hasVertexWeight,\
    \ std::vector<Vertex>, Empty> weight;\n    Graph(int _n) : G(_n) {\n        if\
    \ constexpr (hasVertexWeight) weight.resize(_n);\n    }\n    int n() const { return\
    \ G.size(); }\n    int m() const { return edges.size(); }\n    int opposite(int\
    \ u, int eid) const { return edges[eid].from ^ edges[eid].to ^ u; }\n    auto&\
    \ edge(int idx) {\n        return edges[idx]; \n    }\n    auto &vertex(int idx)\
    \ requires (hasVertexWeight) {\n        return weight[idx];\n    }\n    const\
    \ auto& edge(int idx) const {\n        return edges[idx]; \n    }\n    const auto\
    \ &vertex(int idx) const requires (hasVertexWeight) {\n        return weight[idx];\n\
    \    }\n    auto &vertex_weight() requires (hasVertexWeight) {\n        return\
    \ weight;\n    }\n    const auto &vertex_weight() const requires (hasVertexWeight)\
    \ {\n        return weight;\n    }\n    void set_vertex_weight(const auto &vec)\
    \ {\n        for (int i = 0; i < n(); ++i)\n            weight[i] = vec[i];\n\
    \    }\n    void add_edge(int u, int v, const auto &w) requires (hasEdgeWeight)\
    \ {\n        G[u].emplace_back(v, edges.size());\n        if constexpr (!directed)\
    \ G[v].emplace_back(u, edges.size());\n        edges.emplace_back(u, v, w);\n\
    \    }\n    void add_edge(int u, int v) requires (!hasEdgeWeight) {\n        G[u].emplace_back(v,\
    \ edges.size());\n        if constexpr (!directed) G[v].emplace_back(u, edges.size());\n\
    \        edges.emplace_back(u, v);\n    }\n    void add_edge(const edge_v &e)\
    \ {\n        G[e.from].emplace_back(e.to, edges.size());\n        if constexpr\
    \ (!directed) G[e.to].emplace_back(e.from, edges.size());\n        edges.emplace_back(e);\n\
    \    }\n    void pop_edge() {\n        G[edges.back().from].pop_back();\n    \
    \    if constexpr (!directed) G[edges.back().to].pop_back();\n        edges.pop_back();\n\
    \    }\n    std::vector<int> in_degree() const {\n        std::vector<int> res(n());\n\
    \        for (auto &e : edges) {\n            if constexpr (!is_directed) ++res[e.from];\n\
    \            ++res[e.to];\n        }\n        return res;\n    }\n    virtual\
    \ std::vector<int> out_degree() const {\n        std::vector<int> res(n());\n\
    \        for (auto &e : edges) {\n            if constexpr (!is_directed) ++res[e.to];\n\
    \            ++res[e.from];\n        }\n        return res;\n    }\n    std::vector<std::pair<int,\
    \ int>>& operator[](int idx) {\n        return G[idx];\n    }\n    const std::vector<std::pair<int,\
    \ int>>& operator[](int idx) const {\n        return G[idx];\n    }\n    Graph\
    \ reversed() const {\n        Graph res(n());\n        for (auto &e : edges)\n\
    \            res.add_edge(e.reversed());\n        if constexpr (hasVertexWeight)\
    \ res.set_vertex_weight(weight);\n        return res;\n    }\n    std::pair<std::vector<int>,\
    \ std::vector<int>> cycle() const {\n        std::vector<int> vis(this->n());\n\
    \        std::vector<int> res_v, res_e;\n        int cyc_end = -1;\n        auto\
    \ dfs = [&](auto self, int u, int f) -> int {\n            vis[u] = 1;\n     \
    \       for (auto [v, eid] : G[u]) {\n                if (eid == f || vis[v] ==\
    \ 2) continue;\n                if (vis[v] == 1) {\n                    res_v.push_back(u);\n\
    \                    res_e.push_back(eid);\n                    cyc_end = v;\n\
    \                    return 1;\n                }\n                int rt = self(self,\
    \ v, eid);\n                if (rt) {\n                    if (rt == 1) { \n \
    \                       res_e.push_back(eid);\n                        res_v.push_back(u);\n\
    \                    }\n                    if (cyc_end == u) rt = 2;\n      \
    \              return rt;\n                }\n            }\n            vis[u]\
    \ = 2;\n            return 0;\n        };\n        for (int i = 0; i < this->n();\
    \ ++i)\n            if (!vis[i] && dfs(dfs, i, -1))\n                break;\n\
    \        std::ranges::reverse(res_v);\n        std::ranges::reverse(res_e);\n\
    \        return std::make_pair(res_v, res_e);\n    }\n    Graph<true, Edge, Vertex>\
    \ oriented(const std::vector<int> &rk) const requires (!directed) {\n        Graph<true,\
    \ Edge, Vertex> res(this->n());\n        for (auto &e : edges)\n            if\
    \ (rk[e.from] < rk[e.to])\n                res.add_edge(e);\n            else\n\
    \                res.add_edge(e.reversed());\n        return res;\n    }\n   \
    \ Graph induced(const std::vector<int> &subset) const {\n        std::vector<int>\
    \ idx(n(), -1);\n        for (int cnt = 0; int i : subset) idx[i] = cnt++;\n \
    \       Graph res(subset.size());\n        for (auto e : edges) {\n          \
    \  e.from = idx[e.from], e.to = idx[e.to];\n            if (e.to == -1 || e.from\
    \ == -1) continue;\n            res.add_edge(e);\n        }\n        return res;\n\
    \    }\n    std::vector<int> reachable(int s) const {\n        std::vector<int>\
    \ res, vis(n());\n        auto dfs = [&](auto self, int u) -> void {\n       \
    \     vis[u] = 1;\n            for (auto [v, eid] : G[u])\n                if\
    \ (!vis[v])\n                    self(self, v);\n            res.push_back(u);\n\
    \        };\n        dfs(dfs, s);\n        return res;\n    }\n};\n\ntemplate<typename\
    \ Edge = void, typename Vertex = void>\nclass UndirectedGraph : public Graph<false,\
    \ Edge, Vertex> {\npublic:\n    using Graph<false, Edge, Vertex>::Graph;\n   \
    \ std::vector<std::vector<int>> components() {\n        std::vector<std::vector<int>>\
    \ res;\n        std::vector<bool> vis(this->n());\n        auto dfs = [&](auto\
    \ self, int u) -> void {\n            vis[u] = true;\n            res.back().push_back(u);\n\
    \            for (auto [v, eid] : this->G[u])\n                if (!vis[v])\n\
    \                    self(self, v);\n        };\n        for (int i = 0; i < this->n();\
    \ ++i) {\n            if (vis[i]) continue;\n            res.emplace_back();\n\
    \            dfs(dfs, i);\n        }\n        return res;\n    }\n    bool is_connected()\
    \ {\n        return components().size() == 1;\n    }\n};\n#line 2 \"Graph/UnifiedWeight.hpp\"\
    \n\n#line 2 \"Algebra/ValidOperation.hpp\"\n\ntemplate <typename A, typename B>\n\
    concept Addable = !std::is_void_v<A> && !std::is_void_v<B> && requires(A a, B\
    \ b) { a + b; };\n\ntemplate <typename A, typename B>\nconcept Subtractable =\
    \ !std::is_void_v<A> && !std::is_void_v<B> && requires(A a, B b) { a - b; };\n\
    \ntemplate <typename A, typename B>\nconcept Multiplicable = !std::is_void_v<A>\
    \ && !std::is_void_v<B> && requires(A a, B b) { a * b; };\n\ntemplate <typename\
    \ A, typename B>\nconcept AssignAddable = !std::is_void_v<A> && !std::is_void_v<B>\
    \ && requires(A a, B b) { a += b; };\n\ntemplate <typename A, typename B>\nconcept\
    \ AssignSubtractable = !std::is_void_v<A> && !std::is_void_v<B> && requires(A\
    \ a, B b) { a -= b; };\n#line 4 \"Graph/UnifiedWeight.hpp\"\n\ntemplate <typename\
    \ Edge, typename Vertex>\nstruct UnifiedWeight {\n    using type = std::conditional_t<std::is_void_v<Vertex>,\
    \ Edge, Vertex>;\n};\n\ntemplate <typename Edge, typename Vertex>\nusing UnifiedWeight_t\
    \ = typename UnifiedWeight<Edge, Vertex>::type;\n\ntemplate <typename Edge, typename\
    \ Vertex>\nconcept AddableUnifiedWeight = \n    (std::is_void_v<Vertex> && Addable<Edge,\
    \ Edge>) ||\n    (Addable<Vertex, Vertex> && (std::is_void_v<Edge> || Addable<Vertex,\
    \ Edge>));\n#line 6 \"Tree/Tree.hpp\"\n\ntemplate<typename Edge = void, typename\
    \ Vertex = void, bool IsForest = false>\nclass Tree : public Graph<false, Edge,\
    \ Vertex> {\npublic:\n    using super = Graph<false, Edge, Vertex>;\n    using\
    \ super::hasEdgeWeight;\n    using super::hasVertexWeight;\n    using WeightType\
    \ = UnifiedWeight_t<Edge, Vertex>;\n    int current_root;\n    std::vector<int>\
    \ pa, dfs_in, dfs_out;\n    std::vector<int> preorder, postorder;\n    Tree(int\
    \ n): super(n), current_root(-1) {}\n    Tree(const super &graph, const std::vector<int>\
    \ &edge_index): super(graph.n()), current_root(-1) {\n        assert(int(edge_index.size())\
    \ + 1 == this->n());\n        for (int eid : edge_index)\n            this->add_edge(graph.edge(eid));\n\
    \    }\n    void traverse(int root = 0) {\n        current_root = root;\n    \
    \    pa.assign(this->n(), -1);\n        dfs_in.assign(this->n(), -1);\n      \
    \  dfs_out.assign(this->n(), -1);\n        preorder.clear(), preorder.reserve(this->n());\n\
    \        postorder.clear(), postorder.reserve(this->n());\n        int dft = -1;\n\
    \        auto dfs = [&](auto& self, int u, int f) -> void {\n            pa[u]\
    \ = f;\n            dfs_in[u] = ++dft;\n            preorder.push_back(u);\n \
    \           for (auto [v, eid] : this->G[u])\n                if (eid != f)\n\
    \                    self(self, v, eid);\n            dfs_out[u] = dft;\n    \
    \        postorder.push_back(u);\n        };\n        if (root != -1) dfs(dfs,\
    \ root, -1);\n        if constexpr (IsForest) {\n            for (int i = 0; i\
    \ < this->n(); ++i)\n                if (dfs_in[i] == -1) dfs(dfs, i, -1);\n \
    \       }\n    }\n    bool ancestor(int u, int v) const {\n        return dfs_in[u]\
    \ <= dfs_in[v] && dfs_out[v] <= dfs_out[u];\n    }\n    void run_order(const std::vector<int>\
    \ &order, const auto &func) {\n        for (int i : order)\n            func(i);\n\
    \    }\n    void predfs(const auto &func) {\n        run_order(preorder, func);\n\
    \    }\n    void postdfs(const auto &func) {\n        run_order(postorder, func);\n\
    \    }\n    int parent(int u) const {\n        if (pa[u] == -1) return u;\n  \
    \      return this->opposite(u, pa[u]);\n    }\n    int parent_eid(int u) const\
    \ {\n        return pa[u];\n    }\n    super::edge_v& parent_edge(int u) {\n \
    \       assert(pa[u] != -1);\n        return this->edge(pa[u]);\n    }\n    super::edge_v\
    \ parent_edge(int u) const {\n        assert(pa[u] != -1);\n        return this->edge(pa[u]);\n\
    \    }\n    std::vector<int> parents(int root = -1) {\n        if (current_root\
    \ == -1 || (root != -1 && current_root != root)) {\n            assert(root !=\
    \ -1);\n            traverse(root);\n        }\n        std::vector<int> res(this->n());\n\
    \        for (int i = 0; i < this->n(); ++i)\n            res[i] = parent(i);\n\
    \        return res;\n    }\n    std::vector<int> depth(int root = -1) {\n   \
    \     if (current_root == -1 || (root != -1 && current_root != root)) {\n    \
    \        assert(root != -1);\n            traverse(root);\n        }\n       \
    \ std::vector<int> res(this->n());\n        predfs([&](int u) {\n            if\
    \ (parent_eid(u) != -1)\n                res[u] = res[parent(u)] + 1;\n      \
    \  });\n        return res;\n    }\n    auto distance_edge(int root = -1) requires\
    \ (hasEdgeWeight) {\n        if (current_root == -1 || (root != -1 && current_root\
    \ != root)) {\n            assert(root != -1);\n            traverse(root);\n\
    \        }\n        std::vector<Edge> res(this->n());\n        predfs([&](int\
    \ u) {\n            if (parent_eid(u) != -1)\n                res[u] = res[parent(u)]\
    \ + parent_edge(u).weight;\n        });\n        return res;\n    }\n    auto\
    \ weighted_distance(int root = -1) requires (AddableUnifiedWeight<Edge, Vertex>)\
    \ {\n        if (current_root == -1 || (root != -1 && current_root != root)) {\n\
    \            assert(root != -1);\n            traverse(root);\n        }\n   \
    \     std::vector<WeightType> res(this->n());\n        predfs([&](int u) {\n \
    \           res[u] = WeightType();\n            if (parent_eid(u) != -1) {\n \
    \               res[u] = res[parent(u)];\n                if constexpr (hasEdgeWeight)\n\
    \                    res[u] = res[u] + parent_edge(u).weight;\n            }\n\
    \            if constexpr (hasVertexWeight)\n                res[u] = res[u] +\
    \ this->weight[u];\n        });\n        return res;\n    }\n    std::vector<int>\
    \ subtree_size(int root = -1) {\n        if (current_root == -1 || (root != -1\
    \ && current_root != root)) {\n            assert(root != -1);\n            traverse(root);\n\
    \        }\n        std::vector<int> res(this->n(), 1);\n        postdfs([&](int\
    \ u) {\n            for (auto [v, eid] : this->G[u])\n                if (eid\
    \ != parent_eid(u))\n                    res[u] += res[v];\n        });\n    \
    \    return res;\n    }\n    std::vector<int> path(int u, int v, int root = -1)\
    \ {\n        if (current_root == -1 || (root != -1 && current_root != root)) {\n\
    \            if (root == -1) root = 0;\n            traverse(root);\n        }\n\
    \        std::vector<int> lft, rgt;\n        while (!ancestor(v, u)) {\n     \
    \       rgt.push_back(v);\n            v = parent(v);\n        }\n        while\
    \ (u != v) {\n            lft.push_back(u);\n            u = parent(u);\n    \
    \    }\n        lft.push_back(u);\n        lft.insert(lft.end(), rgt.rbegin(),\
    \ rgt.rend());\n        return lft; \n    }\n    unsigned long long shift_hash_value(unsigned\
    \ long long z) {\n        z ^= z >> 12; z ^= z << 25; z ^= z >> 27;\n        return\
    \ z * 2685821657736338717LL;\n    }\n    std::vector<unsigned long long> hash_values(int\
    \ root = -1, unsigned long long seed = 7122) {\n        if (current_root == -1\
    \ || (root != -1 && current_root != root)) {\n            if (root == -1) root\
    \ = 0;\n            traverse(root);\n        }\n        std::vector<unsigned long\
    \ long> res(this->n());\n        postdfs([&](int u) {\n            res[u] = seed;\n\
    \            for (auto [v, eid] : this->G[u])\n                if (eid != parent_eid(u))\n\
    \                    res[u] += res[v];\n            res[u] = shift_hash_value(res[u]);\n\
    \        });\n        return res;\n    }\n};\n#line 2 \"DataStructure/Doubling.hpp\"\
    \n\n#line 2 \"Algebra/Monoid/concept.hpp\"\n\n#line 4 \"Algebra/Monoid/concept.hpp\"\
    \n\ntemplate<typename T>\nconcept isMonoid = Addable<T, T> && std::default_initializable<T>;\n\
    \ntemplate<typename T>\nconcept isCommutativeMonoid = isMonoid<T>;\n#line 4 \"\
    DataStructure/Doubling.hpp\"\n\ntemplate<class Value, bool ImplicitJump = false>\n\
    class Doubling {\n    struct Empty {};\n    static constexpr bool hasValue = isMonoid<Value>;\n\
    \    static_assert(hasValue || !ImplicitJump);\n    inline int get_nxt(int j,\
    \ int i) const {\n        if constexpr (ImplicitJump) return std::min(n - 1, i\
    \ + (1 << j));\n        else return nxt[j][i];\n    }\n    void build() {\n  \
    \      for (int j = 1; j < max_log; ++j)\n            for (int i = 0; i < n; ++i)\
    \ {\n                if constexpr (!ImplicitJump) nxt[j][i] = nxt[j - 1][nxt[j\
    \ - 1][i]];\n                if constexpr (hasValue) val[j][i] = val[j - 1][i]\
    \ + val[j - 1][get_nxt(j - 1, i)]; \n            }\n    }\npublic:\n    int n,\
    \ max_log;\n    [[no_unique_address]] std::conditional_t<ImplicitJump, Empty,\
    \ std::vector<std::vector<int>>> nxt;\n    [[no_unique_address]] std::conditional_t<hasValue,\
    \ std::vector<std::vector<Value>>, Empty> val; \n    Doubling() : n(0), max_log(0)\
    \ {}\n    Doubling(int _n, const std::ranges::range auto &init_nxt) requires (!hasValue\
    \ && !ImplicitJump) : n(_n), max_log(std::bit_width(static_cast<unsigned int>(n))\
    \ + 1) { \n        nxt.assign(max_log, std::vector<int>(n)); \n        std::ranges::copy(init_nxt,\
    \ nxt[0].begin());\n        build(); \n    }\n    Doubling(int _n, const std::ranges::range\
    \ auto &init_val) requires (hasValue && ImplicitJump) : n(_n), max_log(std::bit_width(static_cast<unsigned\
    \ int>(n)) + 1) { \n        val.assign(max_log, std::vector<Value>(n)); \n   \
    \     std::ranges::copy(init_val, val[0].begin());\n        build(); \n    }\n\
    \    Doubling(int _n, const std::ranges::range auto &init_nxt, const std::ranges::range\
    \ auto &init_val) requires (hasValue && !ImplicitJump) : n(_n), max_log(std::bit_width(static_cast<unsigned\
    \ int>(n)) + 1) { \n        nxt.assign(max_log, std::vector<int>(n)); \n     \
    \   val.assign(max_log, std::vector<Value>(n)); \n        std::ranges::copy(init_nxt,\
    \ nxt[0].begin());\n        std::ranges::copy(init_val, val[0].begin());\n   \
    \     build(); \n    }\n    template<typename F_cond>\n    int maximal_prefix(int\
    \ u, F_cond cond) {\n        if (!cond(u)) return -1;\n        for (int i = max_log\
    \ - 1; i >= 0; --i)\n            if (cond(get_nxt(i, u)))\n                u =\
    \ get_nxt(i, u);\n        return u;\n    }\n    template<typename F_cond>\n  \
    \  auto maximal_prefix_prod(int u, F_cond cond) requires (hasValue) {\n      \
    \  if (!cond(u)) return std::make_pair(Value(), -1);\n        Value res = Value();\n\
    \        for (int i = max_log - 1; i >= 0; --i)\n            if (cond(get_nxt(i,\
    \ u))) {\n                res = res + val[i][u];\n                u = get_nxt(i,\
    \ u);\n            }\n        return std::make_pair(res, u);\n    }\n    int step(int\
    \ u, int d) {\n        for (; d; d -= d & -d) u = get_nxt(std::__lg(d & -d), u);\n\
    \        return u;\n    }\n};\n#line 6 \"Tree/TreeTools.hpp\"\n\ntemplate<typename\
    \ Edge = void, typename Vertex = void, bool IsForest = false>\nclass TreeTools\
    \ : public Tree<Edge, Vertex, IsForest> {\npublic:\n    using super = Tree<Edge,\
    \ Vertex, IsForest>;\n    using super::Tree;\n    using super::hasEdgeWeight;\n\
    \    using super::hasVertexWeight;\n    using typename super::WeightType;\n  \
    \  static constexpr bool hasWeight = !std::is_same_v<WeightType, void>;\n    static\
    \ constexpr bool hasAddition = ((!hasEdgeWeight || !hasVertexWeight) && Addable<WeightType,\
    \ WeightType>) || \n                                        ((hasEdgeWeight &&\
    \ hasVertexWeight) && Addable<Vertex, Edge>); \n    static constexpr bool hasSubtract\
    \ = Subtractable<WeightType, WeightType>; \n    std::vector<int> dep;\n    Doubling<std::conditional_t<hasAddition,\
    \ WeightType, void>, false> pa_table;\n    struct Empty {};\n    [[no_unique_address]]\
    \ std::conditional_t<hasWeight, std::vector<std::vector<WeightType>>, Empty> data;\n\
    \    [[no_unique_address]] std::conditional_t<hasWeight, std::vector<WeightType>,\
    \ Empty> rootpath;\n    void build_rootpath(int root = -1) {\n        if (this->current_root\
    \ == -1 || (root != -1 && this->current_root != root)) {\n            if (root\
    \ == -1) root = 0;\n            this->traverse(root);\n        }\n        this->depth().swap(dep);\n\
    \        if constexpr (hasAddition) {\n            super::weighted_distance().swap(rootpath);\n\
    \        }\n    }\n    void build_patable(int root = -1) {\n        if (this->current_root\
    \ == -1 || (root != -1 && this->current_root != root)) {\n            if (root\
    \ == -1) root = 0;\n            this->traverse(root);\n        }\n        if constexpr\
    \ (hasAddition) pa_table = decltype(pa_table)(this->n(), this->parents(), std::views::iota(0,\
    \ this->n()) | std::views::transform([&](int i) {\n            WeightType res\
    \ = WeightType();\n            if constexpr (this->hasEdgeWeight && this->hasVertexWeight)\
    \ {\n                res = this->weight[i];\n                if (this->parent_eid(i)\
    \ != -1) res = res + this->parent_edge(i).weight;\n            }\n           \
    \ else if constexpr (this->hasEdgeWeight) {\n                if (this->parent_eid(i)\
    \ != -1) res = this->parent_edge(i).weight; \n            }\n            else\
    \ if constexpr (this->hasVertexWeight) {\n                res = this->weight[i];\n\
    \            }\n            return res;\n        }));\n        else pa_table =\
    \ decltype(pa_table)(this->n(), this->parents()); \n    }\n    bool same_tree(int\
    \ u, int v) requires (IsForest) {\n        return pa_table.nxt.back()[u] == pa_table.nxt.back()[v];\
    \  \n    }\n    int lca(int u, int v) {\n        if (this->ancestor(u, v)) return\
    \ u;\n        if (this->ancestor(v, u)) return v;\n        u = pa_table.maximal_prefix(u,\
    \ [&](int x) { return !this->ancestor(x, v); });\n        return pa_table.nxt[0][u];\n\
    \    }\n    // be aware of difference in reverse direction edges, this function\
    \ only support this when v is an ancestor of u\n    WeightType path_weight(int\
    \ u, int v) requires (hasAddition) {\n        assert(pa_table.n > 0);\n      \
    \  WeightType res = WeightType();\n        if (!this->ancestor(u, v)) {\n    \
    \        std::tie(res, u) = pa_table.maximal_prefix_prod(u, [&](int x) { return\
    \ !this->ancestor(x, v); });\n            res = res + pa_table.val[0][u];\n  \
    \          u = pa_table.nxt[0][u];\n        }\n        if constexpr (hasVertexWeight)\
    \ res = res + this->weight[u];\n        if (!this->ancestor(v, u)) {\n       \
    \     auto [oppo, _v] = pa_table.maximal_prefix_prod(v, [&](int x) { return !this->ancestor(x,\
    \ u); });\n            res = res + oppo + pa_table.val[0][_v];\n        }\n  \
    \      return res;\n    }\n    int distance(int u, int v, int _lca = -1) {\n \
    \       if (dep.empty()) build_rootpath();\n        if (_lca == -1) _lca = lca(u,\
    \ v);\n        return dep[u] + dep[v] - dep[_lca] * 2;\n    }\n    auto weighted_distance(int\
    \ u, int v, int _lca = -1) requires (hasAddition && hasSubtract) {\n        if\
    \ (dep.empty()) build_rootpath();\n        if (_lca == -1) _lca = lca(u, v);\n\
    \        WeightType res = rootpath[u] + rootpath[v] - rootpath[_lca] - rootpath[_lca];\n\
    \        if constexpr (hasVertexWeight) res = res + this->weight[_lca];\n    \
    \    return res;\n    }\n    int step(int u, int v, int d, int _lca = -1) {\n\
    \        if (_lca == -1) _lca = lca(u, v);\n        if (d > distance(u, v, _lca))\n\
    \            return -1;\n        if (this->ancestor(u, v)) { \n            std::swap(u,\
    \ v);\n            d = distance(u, v, _lca) - d;\n        }\n        if (this->ancestor(v,\
    \ u)) return pa_table.step(u, d);\n        if (d <= distance(u, _lca, _lca))\n\
    \            return step(u, _lca, d, _lca);\n        d -= distance(u, _lca, _lca);\n\
    \        return step(v, _lca, distance(v, _lca, _lca) - d, _lca);\n    }\n};\n"
  code: "#pragma once\n\n#include \"Tree/Tree.hpp\"\n#include \"DataStructure/Doubling.hpp\"\
    \n#include \"Algebra/ValidOperation.hpp\"\n\ntemplate<typename Edge = void, typename\
    \ Vertex = void, bool IsForest = false>\nclass TreeTools : public Tree<Edge, Vertex,\
    \ IsForest> {\npublic:\n    using super = Tree<Edge, Vertex, IsForest>;\n    using\
    \ super::Tree;\n    using super::hasEdgeWeight;\n    using super::hasVertexWeight;\n\
    \    using typename super::WeightType;\n    static constexpr bool hasWeight =\
    \ !std::is_same_v<WeightType, void>;\n    static constexpr bool hasAddition =\
    \ ((!hasEdgeWeight || !hasVertexWeight) && Addable<WeightType, WeightType>) ||\
    \ \n                                        ((hasEdgeWeight && hasVertexWeight)\
    \ && Addable<Vertex, Edge>); \n    static constexpr bool hasSubtract = Subtractable<WeightType,\
    \ WeightType>; \n    std::vector<int> dep;\n    Doubling<std::conditional_t<hasAddition,\
    \ WeightType, void>, false> pa_table;\n    struct Empty {};\n    [[no_unique_address]]\
    \ std::conditional_t<hasWeight, std::vector<std::vector<WeightType>>, Empty> data;\n\
    \    [[no_unique_address]] std::conditional_t<hasWeight, std::vector<WeightType>,\
    \ Empty> rootpath;\n    void build_rootpath(int root = -1) {\n        if (this->current_root\
    \ == -1 || (root != -1 && this->current_root != root)) {\n            if (root\
    \ == -1) root = 0;\n            this->traverse(root);\n        }\n        this->depth().swap(dep);\n\
    \        if constexpr (hasAddition) {\n            super::weighted_distance().swap(rootpath);\n\
    \        }\n    }\n    void build_patable(int root = -1) {\n        if (this->current_root\
    \ == -1 || (root != -1 && this->current_root != root)) {\n            if (root\
    \ == -1) root = 0;\n            this->traverse(root);\n        }\n        if constexpr\
    \ (hasAddition) pa_table = decltype(pa_table)(this->n(), this->parents(), std::views::iota(0,\
    \ this->n()) | std::views::transform([&](int i) {\n            WeightType res\
    \ = WeightType();\n            if constexpr (this->hasEdgeWeight && this->hasVertexWeight)\
    \ {\n                res = this->weight[i];\n                if (this->parent_eid(i)\
    \ != -1) res = res + this->parent_edge(i).weight;\n            }\n           \
    \ else if constexpr (this->hasEdgeWeight) {\n                if (this->parent_eid(i)\
    \ != -1) res = this->parent_edge(i).weight; \n            }\n            else\
    \ if constexpr (this->hasVertexWeight) {\n                res = this->weight[i];\n\
    \            }\n            return res;\n        }));\n        else pa_table =\
    \ decltype(pa_table)(this->n(), this->parents()); \n    }\n    bool same_tree(int\
    \ u, int v) requires (IsForest) {\n        return pa_table.nxt.back()[u] == pa_table.nxt.back()[v];\
    \  \n    }\n    int lca(int u, int v) {\n        if (this->ancestor(u, v)) return\
    \ u;\n        if (this->ancestor(v, u)) return v;\n        u = pa_table.maximal_prefix(u,\
    \ [&](int x) { return !this->ancestor(x, v); });\n        return pa_table.nxt[0][u];\n\
    \    }\n    // be aware of difference in reverse direction edges, this function\
    \ only support this when v is an ancestor of u\n    WeightType path_weight(int\
    \ u, int v) requires (hasAddition) {\n        assert(pa_table.n > 0);\n      \
    \  WeightType res = WeightType();\n        if (!this->ancestor(u, v)) {\n    \
    \        std::tie(res, u) = pa_table.maximal_prefix_prod(u, [&](int x) { return\
    \ !this->ancestor(x, v); });\n            res = res + pa_table.val[0][u];\n  \
    \          u = pa_table.nxt[0][u];\n        }\n        if constexpr (hasVertexWeight)\
    \ res = res + this->weight[u];\n        if (!this->ancestor(v, u)) {\n       \
    \     auto [oppo, _v] = pa_table.maximal_prefix_prod(v, [&](int x) { return !this->ancestor(x,\
    \ u); });\n            res = res + oppo + pa_table.val[0][_v];\n        }\n  \
    \      return res;\n    }\n    int distance(int u, int v, int _lca = -1) {\n \
    \       if (dep.empty()) build_rootpath();\n        if (_lca == -1) _lca = lca(u,\
    \ v);\n        return dep[u] + dep[v] - dep[_lca] * 2;\n    }\n    auto weighted_distance(int\
    \ u, int v, int _lca = -1) requires (hasAddition && hasSubtract) {\n        if\
    \ (dep.empty()) build_rootpath();\n        if (_lca == -1) _lca = lca(u, v);\n\
    \        WeightType res = rootpath[u] + rootpath[v] - rootpath[_lca] - rootpath[_lca];\n\
    \        if constexpr (hasVertexWeight) res = res + this->weight[_lca];\n    \
    \    return res;\n    }\n    int step(int u, int v, int d, int _lca = -1) {\n\
    \        if (_lca == -1) _lca = lca(u, v);\n        if (d > distance(u, v, _lca))\n\
    \            return -1;\n        if (this->ancestor(u, v)) { \n            std::swap(u,\
    \ v);\n            d = distance(u, v, _lca) - d;\n        }\n        if (this->ancestor(v,\
    \ u)) return pa_table.step(u, d);\n        if (d <= distance(u, _lca, _lca))\n\
    \            return step(u, _lca, d, _lca);\n        d -= distance(u, _lca, _lca);\n\
    \        return step(v, _lca, distance(v, _lca, _lca) - d, _lca);\n    }\n};\n"
  dependsOn:
  - Tree/Tree.hpp
  - Graph/base.hpp
  - Graph/UnifiedWeight.hpp
  - Algebra/ValidOperation.hpp
  - DataStructure/Doubling.hpp
  - Algebra/Monoid/concept.hpp
  isVerificationFile: false
  path: Tree/TreeTools.hpp
  requiredBy: []
  timestamp: '2026-11-07 14:46:12+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/1_library_checker/tree/jump_on_tree.test.cpp
  - test/1_library_checker/tree/lca.test.cpp
documentation_of: Tree/TreeTools.hpp
layout: document
redirect_from:
- /library/Tree/TreeTools.hpp
- /library/Tree/TreeTools.hpp.html
title: Tree/TreeTools.hpp
---
