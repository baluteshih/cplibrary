---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Graph/ReportAndRun.hpp
    title: Report-and-Run
  - icon: ':heavy_check_mark:'
    path: Graph/base.hpp
    title: Graph/base.hpp
  - icon: ':question:'
    path: assumption.hpp
    title: assumption.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/aplusb
    links:
    - https://judge.yosupo.jp/problem/aplusb
  bundledCode: "#line 1 \"test/0_custom/ReportAndRun.test.cpp\"\n#define PROBLEM \"\
    https://judge.yosupo.jp/problem/aplusb\"\n#line 2 \"assumption.hpp\"\n\n#include\
    \ <cassert>\n#include <bits/stdc++.h>\n#line 3 \"test/0_custom/ReportAndRun.test.cpp\"\
    \n\n#line 2 \"Graph/ReportAndRun.hpp\"\n\n#line 2 \"Graph/base.hpp\"\n\ntemplate<typename\
    \ W>\nstruct edge_data {\n    int from, to;\n    W weight;\n    edge_data() =\
    \ default;\n    edge_data(int u, int v, const W &w) : from(u), to(v), weight(w)\
    \ {}\n};\ntemplate<>\nstruct edge_data<void> { \n    int from, to; \n    edge_data()\
    \ = default;\n    edge_data(int u, int v) : from(u), to(v) {}\n};\n\ntemplate<bool\
    \ directed = true, typename Edge = void, typename Vertex = void>\nclass Graph\
    \ {\npublic:\n    static constexpr bool is_directed = directed;\n    static constexpr\
    \ bool hasEdgeWeight = !std::is_same_v<Edge, void>;\n    static constexpr bool\
    \ hasVertexWeight = !std::is_same_v<Vertex, void>;\n    static constexpr bool\
    \ hasEdgeWeightReverse = requires(Edge v) { v.reverse(); };\n    using edge_value_type\
    \ = Edge;\n    using vertex_value_type = Vertex;\n    struct Empty {};\n    struct\
    \ edge_v : public edge_data<Edge> {\n        using edge_data<Edge>::edge_data;\n\
    \        template <typename OtherEdge>\n        edge_v(const OtherEdge &other)\
    \ requires(hasEdgeWeight && requires(OtherEdge o) { o.weight; })\n           \
    \ : edge_data<Edge>(other.from, other.to, other.weight) {}\n        template <typename\
    \ OtherEdge>\n        edge_v(const OtherEdge &other) requires(!hasEdgeWeight ||\
    \ !requires(OtherEdge o) { o.weight; })\n            : edge_data<Edge>(other.from,\
    \ other.to) {}\n        edge_v reversed() const {\n            edge_v res(*this);\n\
    \            std::swap(res.from, res.to);\n            if constexpr (hasEdgeWeightReverse)\
    \ res.weight.reverse();\n            return res;\n        }\n        friend std::ostream&\
    \ operator<<(std::ostream& os, const edge_v &v) {\n            os << \"(\" <<\
    \ v.from << \"->\" << v.to;\n            if constexpr (hasEdgeWeight) os << \"\
    , \" << v.weight;\n            os << \")\";\n            return os;\n        }\n\
    \    };\n    std::vector<std::vector<std::pair<int, int>>> G;\n    std::vector<edge_v>\
    \ edges;\n    [[no_unique_address]] std::conditional_t<hasVertexWeight, std::vector<Vertex>,\
    \ Empty> weight;\n    Graph(int _n) : G(_n) {\n        if constexpr (hasVertexWeight)\
    \ weight.resize(_n);\n    }\n    int n() const { return G.size(); }\n    int m()\
    \ const { return edges.size(); }\n    int opposite(int u, int eid) const { return\
    \ edges[eid].from ^ edges[eid].to ^ u; }\n    auto& edge(int idx) {\n        return\
    \ edges[idx]; \n    }\n    auto &vertex(int idx) requires (hasVertexWeight) {\n\
    \        return weight[idx];\n    }\n    const auto& edge(int idx) const {\n \
    \       return edges[idx]; \n    }\n    const auto &vertex(int idx) const requires\
    \ (hasVertexWeight) {\n        return weight[idx];\n    }\n    auto &vertex_weight()\
    \ requires (hasVertexWeight) {\n        return weight;\n    }\n    const auto\
    \ &vertex_weight() const requires (hasVertexWeight) {\n        return weight;\n\
    \    }\n    void set_vertex_weight(const auto &vec) {\n        for (int i = 0;\
    \ i < n(); ++i)\n            weight[i] = vec[i];\n    }\n    void add_edge(int\
    \ u, int v, const auto &w) requires (hasEdgeWeight) {\n        G[u].emplace_back(v,\
    \ edges.size());\n        if constexpr (!directed) G[v].emplace_back(u, edges.size());\n\
    \        edges.emplace_back(u, v, w);\n    }\n    void add_edge(int u, int v)\
    \ requires (!hasEdgeWeight) {\n        G[u].emplace_back(v, edges.size());\n \
    \       if constexpr (!directed) G[v].emplace_back(u, edges.size());\n       \
    \ edges.emplace_back(u, v);\n    }\n    void add_edge(const edge_v &e) {\n   \
    \     G[e.from].emplace_back(e.to, edges.size());\n        if constexpr (!directed)\
    \ G[e.to].emplace_back(e.from, edges.size());\n        edges.emplace_back(e);\n\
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
    \ {\n        return components().size() == 1;\n    }\n};\n#line 4 \"Graph/ReportAndRun.hpp\"\
    \n\n// Kawarabayashi & Kohara, Report-and-Run (arXiv:2612.03886v1).\n// Nonnegative\
    \ weights, exact addition. Reserve numeric_limits<T>::max() for infinity.\ntemplate<typename\
    \ T>\nclass ReportAndRun : public Graph<true, T> {\n    using super = Graph<true,\
    \ T>;\n    inline static const T inf = std::numeric_limits<T>::max();\n    struct\
    \ Label {\n        T dist;\n        int hops, v, last;\n        auto key() const\
    \ { return std::tie(dist, hops, v); }\n    };\n    std::vector<std::unordered_map<int,\
    \ int>> sparse_parent;\n\n    // Use the parent table for ranks until all rounds\
    \ are complete.\n    auto run(int k, auto &rank) const {\n        int n = this->n();\n\
    \        auto index = [&](int s, int v) {\n            if constexpr (requires\
    \ { rank[s].find(v); }) {\n                auto it = rank[s].find(v);\n      \
    \          return it == rank[s].end() ? -1 : it->second;\n            } else return\
    \ rank[s][v];\n        };\n        std::vector<std::vector<Label>> order(n), stack(n);\n\
    \        for (int s = 0; s < n; ++s) {\n            rank[s][s] = 0;\n        \
    \    order[s].push_back({T(0), 0, s, -1});\n        }\n        if (k <= 1) return\
    \ order;\n\n        const int limit = std::bit_width(unsigned(n));\n        bool\
    \ ordered = std::ranges::any_of(this->G, [=](const auto &adj) {\n            return\
    \ int(adj.size()) > limit;\n        });\n        std::vector<std::vector<int>>\
    \ in(n);\n        std::vector<int> ptr(this->m()), q;\n        std::set<std::tuple<T,\
    \ int, int>> pending;\n        auto priority = [&](int s) {\n            const\
    \ auto &a = stack[s].back();\n            return std::tuple(a.dist, a.hops, s);\n\
    \        };\n        auto schedule = [&](int s) {\n            if (ordered) pending.insert(priority(s));\n\
    \            else q.push_back(s);\n        };\n        auto offer = [&](int s,\
    \ const Label &a, T w, int v, int last) {\n            if constexpr (std::numeric_limits<T>::is_integer)\n\
    \                if (w >= inf - a.dist) return;\n            Label b{T(a.dist\
    \ + w), a.hops + 1, v, last};\n            auto &h = stack[s];\n            if\
    \ (b.dist >= inf || (!h.empty() && b.key() >= h.back().key())) return;\n     \
    \       if (ordered && !h.empty()) {\n                pending.erase(priority(s));\n\
    \                h.pop_back();\n            }\n            h.push_back(b);\n \
    \           if (!in[s].empty()) schedule(s);\n        };\n        for (int r =\
    \ 1; r < k; ++r) {\n            for (auto &row : in) row.clear();\n          \
    \  for (int eid = 0; eid < this->m(); ++eid) {\n                const auto &e\
    \ = this->edge(eid);\n                int s = e.from, u = e.to, &p = ptr[eid];\n\
    \                assert(e.weight >= T(0));\n                if (s == u || int(order[s].size())\
    \ < r) continue;\n                while (p < int(order[u].size()) && index(s,\
    \ order[u][p].v) != -1) ++p;\n                if (p < int(order[u].size())) {\n\
    \                    const auto &a = order[u][p];\n                    offer(s,\
    \ a, e.weight, a.v, a.last == -1 ? eid : a.last);\n                } else if (p\
    \ == r) {\n                    // Equal settled sets. Report u's next candidate\
    \ back to s.\n                    if (in[u].empty() && !stack[u].empty()) schedule(u);\n\
    \                    in[u].push_back(s);\n                }\n            }\n \
    \           while (!q.empty() || !pending.empty()) {\n                int u;\n\
    \                if (ordered) {\n                    u = std::get<2>(*pending.begin());\n\
    \                    pending.erase(pending.begin());\n                } else {\n\
    \                    u = q.back();\n                    q.pop_back();\n      \
    \          }\n                // Extend a settled prefix by the reported last\
    \ edge. Its key\n                // is fixed, so it can enter each source's stack\
    \ only once.\n                int last = stack[u].back().last;\n             \
    \   const auto &e = this->edge(last);\n                for (int s : in[u]) {\n\
    \                    int i = index(s, e.from);\n                    if (i != -1)\
    \ offer(s, order[s][i], e.weight, e.to, last);\n                }\n          \
    \  }\n            bool advanced = false;\n            for (int s = 0; s < n; ++s)\
    \ if (!stack[s].empty()) {\n                auto &h = stack[s];\n            \
    \    order[s].push_back(h.back());\n                rank[s][h.back().v] = r;\n\
    \                h.pop_back();\n                while (!h.empty() && index(s,\
    \ h.back().v) != -1) h.pop_back();\n                advanced = true;\n       \
    \     }\n            if (!advanced) break;\n        }\n        return order;\n\
    \    }\npublic:\n    using super::super;\n    std::vector<std::vector<T>> dis;\n\
    \    std::vector<std::vector<int>> parent_edge;\n    std::vector<std::vector<std::pair<int,\
    \ T>>> nearest;\n\n    // All pairs. Same time bound as solve(n), with direct\
    \ indexing.\n    void solve() {\n        nearest.clear();\n        sparse_parent.clear();\n\
    \        int n = this->n();\n        dis.assign(n, std::vector<T>(n, inf));\n\
    \        parent_edge.assign(n, std::vector<int>(n, -1));\n        auto order =\
    \ run(n, parent_edge);\n        for (int s = 0; s < n; ++s)\n            for (const\
    \ auto &a : order[s]) {\n                dis[s][a.v] = a.dist;\n             \
    \   parent_edge[s][a.v] = a.last;\n            }\n    }\n    // First k reachable\
    \ vertices including the source, by (distance, hops, vertex).\n    // With average\
    \ O(1) hashing and maximum out-degree D, time is\n    // O(k(n+m)(1+min(D, log\
    \ n))) for k >= 1.\n    void solve(int k) {\n        assert(k >= 0);\n       \
    \ int n = this->n();\n        dis.clear();\n        parent_edge.clear();\n   \
    \     nearest.clear();\n        nearest.resize(n);\n        sparse_parent.clear();\n\
    \        sparse_parent.resize(n);\n        if (k == 0) return;\n        auto order\
    \ = run(std::min(k, n), sparse_parent);\n        for (int s = 0; s < n; ++s) {\n\
    \            nearest[s].reserve(order[s].size());\n            for (const auto\
    \ &a : order[s]) {\n                nearest[s].emplace_back(a.v, a.dist);\n  \
    \              sparse_parent[s][a.v] = a.last;\n            }\n        }\n   \
    \ }\n    // After solve(k), only targets in nearest[s] have a stored path.\n \
    \   bool has_path(int s, int t) const {\n        if (!dis.empty()) return dis[s][t]\
    \ != inf;\n        return !sparse_parent.empty() && sparse_parent[s].contains(t);\n\
    \    }\n    // Return vertex IDs or original edge IDs in traversal order, {} if\
    \ absent.\n    std::vector<int> path(int s, int t, bool vertex = true) const {\n\
    \        if (!has_path(s, t)) return {};\n        std::vector<int> res;\n    \
    \    if (vertex) res.push_back(t);\n        while (t != s) {\n            int\
    \ eid = dis.empty() ? sparse_parent[s].at(t) : parent_edge[s][t];\n          \
    \  t = this->edge(eid).from;\n            res.push_back(vertex ? t : eid);\n \
    \       }\n        std::ranges::reverse(res);\n        return res;\n    }\n};\n\
    #line 5 \"test/0_custom/ReportAndRun.test.cpp\"\n\ntemplate<typename T>\nvoid\
    \ check(ReportAndRun<T> &rr) {\n    const int n = rr.n();\n    const T inf = std::numeric_limits<T>::max();\n\
    \    std::vector dis(n, std::vector<T>(n, inf));\n    std::vector hops(n, std::vector<int>(n));\n\
    \    for (int i = 0; i < n; ++i) dis[i][i] = 0;\n    for (const auto &e : rr.edges)\
    \ {\n        if (e.weight >= dis[e.from][e.to]) continue;\n        dis[e.from][e.to]\
    \ = e.weight;\n        hops[e.from][e.to] = 1;\n    }\n    for (int k = 0; k <\
    \ n; ++k)\n        for (int i = 0; i < n; ++i)\n            for (int j = 0; j\
    \ < n; ++j)\n                if (dis[i][k] != inf && dis[k][j] != inf) {\n   \
    \                 auto path = std::make_pair(dis[i][k] + dis[k][j], hops[i][k]\
    \ + hops[k][j]);\n                    if (path < std::make_pair(dis[i][j], hops[i][j]))\n\
    \                        std::tie(dis[i][j], hops[i][j]) = path;\n           \
    \     }\n    auto check_path = [&](int s, int t, bool found) {\n        assert(rr.has_path(s,\
    \ t) == found);\n        auto vertices = rr.path(s, t), edges = rr.path(s, t,\
    \ false);\n        if (!found) {\n            assert(vertices.empty() && edges.empty());\n\
    \            return;\n        }\n        assert(vertices.size() == edges.size()\
    \ + 1);\n        assert(vertices.front() == s && vertices.back() == t);\n    \
    \    assert(int(edges.size()) == hops[s][t]);\n        T cost = 0;\n        for\
    \ (int i = 0; i < int(edges.size()); ++i) {\n            const auto &e = rr.edge(edges[i]);\n\
    \            assert(e.from == vertices[i] && e.to == vertices[i + 1]);\n     \
    \       cost += e.weight;\n        }\n        assert(cost == dis[s][t]);\n   \
    \ };\n    rr.solve();\n    assert(rr.dis == dis);\n    for (int s = 0; s < n;\
    \ ++s)\n        for (int t = 0; t < n; ++t) check_path(s, t, dis[s][t] != inf);\n\
    \    std::vector<std::vector<std::pair<int, T>>> expected(n);\n    for (int s\
    \ = 0; s < n; ++s) {\n        for (int v = 0; v < n; ++v)\n            if (dis[s][v]\
    \ != inf) expected[s].emplace_back(v, dis[s][v]);\n        std::ranges::sort(expected[s],\
    \ {}, [&](const auto &entry) {\n            int v = entry.first;\n           \
    \ return std::tuple(dis[s][v], hops[s][v], v);\n        });\n    }\n    for (int\
    \ k = n + 1; k >= 0; --k) {\n        for (auto &row : expected) if (int(row.size())\
    \ > k) row.resize(k);\n        rr.solve(k);\n        assert(rr.nearest == expected\
    \ && rr.dis.empty() && rr.parent_edge.empty());\n        for (int s = 0; s < n;\
    \ ++s) {\n            std::vector<bool> selected(n);\n            for (auto [v,\
    \ d] : expected[s]) selected[v] = true;\n            for (int t = 0; t < n; ++t)\
    \ check_path(s, t, selected[t]);\n        }\n    }\n}\n\nvoid test() {\n    ReportAndRun<long\
    \ long> empty(0), single(1);\n    check(empty);\n    check(single);\n\n    //\
    \ Keep original edge IDs, even after switching modes and adding a shortcut.\n\
    \    ReportAndRun<int> rr(4);\n    rr.add_edge(0, 1, 9);\n    rr.add_edge(0, 1,\
    \ 1);\n    rr.add_edge(1, 2, 0);\n    rr.add_edge(2, 3, 0);\n    rr.solve(3);\n\
    \    assert((rr.path(0, 2, false) == std::vector<int>{1, 2}));\n    assert(!rr.has_path(0,\
    \ 3));\n    rr.solve();\n    assert((rr.path(0, 3, false) == std::vector<int>{1,\
    \ 2, 3}));\n    rr.add_edge(0, 3, 1);\n    rr.solve();\n    assert(rr.parent_edge[0][3]\
    \ == 4 && rr.path(0, 3, false) == std::vector<int>{4});\n\n    // Two hubs, a\
    \ zero-weight cycle, parallel edges and an isolated vertex.\n    ReportAndRun<long\
    \ long> hubs(13);\n    for (int i = 2; i < 12; ++i) {\n        hubs.add_edge(0,\
    \ i, i % 2);\n        hubs.add_edge(i, 1, 0);\n    }\n    hubs.add_edge(1, 0,\
    \ 0);\n    hubs.add_edge(0, 2, 3);\n    hubs.add_edge(1, 1, 0);\n    check(hubs);\n\
    \n    // Parallel edges count once. Break a weight tie by vertex id even after\n\
    \    // a zero-weight prefix.\n    ReportAndRun<long long> cutoff(8);\n    cutoff.add_edge(7,\
    \ 6, 0);\n    cutoff.add_edge(6, 6, 0);\n    cutoff.add_edge(6, 5, 7);\n    cutoff.add_edge(6,\
    \ 5, 0);\n    cutoff.add_edge(6, 5, 0);\n    for (int v = 4; v >= 0; --v) cutoff.add_edge(6,\
    \ v, 1);\n    cutoff.solve(4);\n    assert((cutoff.path(7, 5, false) == std::vector<int>{0,\
    \ 3}));\n    assert((cutoff.path(7, 0, false) == std::vector<int>{0, 9}));\n \
    \   assert(!cutoff.has_path(7, 1));\n    check(cutoff);\n\n    ReportAndRun<long\
    \ long> wide(3);\n    wide.add_edge(0, 1, 2000000000);\n    wide.add_edge(1, 2,\
    \ 2000000000);\n    check(wide);\n\n    // After the zero cycle is settled, reports\
    \ can cross several vertices\n    // in one round. A later report can also change\
    \ just the target ID.\n    auto dependencies = []<typename T>(T w) {\n       \
    \ ReportAndRun<T> g(13);\n        for (int u = 0; u < 8; ++u) {\n            g.add_edge(u,\
    \ (u + 1) % 8, 0);\n            g.add_edge(u, 11, w * (u + 2));\n        }\n \
    \       g.add_edge(0, 4, 0);\n        g.add_edge(1, 10, w);\n        g.add_edge(4,\
    \ 9, w);\n        g.add_edge(7, 8, w);\n        // Cross bit_width(13) = 4 without\
    \ changing any path from the cycle.\n        for (int v = 0; v < 4; ++v) g.add_edge(12,\
    \ v, 0);\n        check(g);\n        g.solve(9);\n        assert((g.path(0, 9)\
    \ == std::vector<int>{0, 4, 9}));\n        assert((g.path(2, 9) == std::vector<int>{2,\
    \ 3, 4, 9}));\n        auto row = g.nearest[0];\n        auto path = g.path(2,\
    \ 9, false);\n        g.add_edge(12, 4, 0);\n        check(g);\n        g.solve(9);\n\
    \        assert(g.nearest[0] == row && g.path(2, 9, false) == path);\n    };\n\
    \    dependencies(1LL << 55);\n    dependencies(0.25);\n    dependencies(0.25L);\n\
    \n    // A detour overflows int even though every finite shortest distance fits.\n\
    \    ReportAndRun<int> large(4);\n    int inf = std::numeric_limits<int>::max();\n\
    \    large.add_edge(0, 1, inf - 5);\n    large.add_edge(1, 2, 10);\n    large.add_edge(0,\
    \ 2, inf - 1);\n    large.solve();\n    assert((large.dis[0] == std::vector<int>{0,\
    \ inf - 5, inf - 1, inf}));\n    for (int loops : {0, 5}) {\n        for (int\
    \ j = 0; j < loops; ++j) large.add_edge(0, 0, 0);\n        large.solve(4);\n \
    \       assert((large.nearest[0] == std::vector<std::pair<int, int>>{\n      \
    \      {0, 0}, {1, inf - 5}, {2, inf - 1}}));\n    }\n\n    // Fixed k must also\
    \ work on inputs too large for an n-by-n table.\n    const int big_n = 20000;\n\
    \    ReportAndRun<int> cycle(big_n), star(big_n);\n    for (int i = 0; i < big_n;\
    \ ++i) {\n        cycle.add_edge(i, (i + 1) % big_n, 0);\n        if (i > 0) {\n\
    \            star.add_edge(0, i, 0);\n            star.add_edge(i, 0, 0);\n  \
    \      }\n    }\n    cycle.solve(3);\n    star.solve(3);\n    for (int s = 0;\
    \ s < big_n; ++s) {\n        assert((cycle.nearest[s] == std::vector<std::pair<int,\
    \ int>>{\n            {s, 0}, {(s + 1) % big_n, 0}, {(s + 2) % big_n, 0}}));\n\
    \        assert((star.nearest[s] == std::vector<std::pair<int, int>>{\n      \
    \      {s, 0}, {s == 0 ? 1 : 0, 0}, {s <= 1 ? 2 : 1, 0}}));\n        assert((cycle.path(s,\
    \ (s + 2) % big_n) == std::vector<int>{s, (s + 1) % big_n, (s + 2) % big_n}));\n\
    \        if (s >= 2) assert((star.path(s, 1) == std::vector<int>{s, 0, 1}));\n\
    \    }\n\n    // Many sources share a zero chain of high-outdegree vertices. Scanning\n\
    \    // the outgoing edges of every settled vertex would cost Theta(k^4).\n  \
    \  const int k = 64, leaves = k * k;\n    ReportAndRun<int> chain(leaves + k +\
    \ (k - 1) * (k - 2));\n    for (int s = 0; s < leaves; ++s) chain.add_edge(s,\
    \ leaves, 0);\n    for (int i = 0; i < k - 1; ++i) {\n        chain.add_edge(leaves\
    \ + i, leaves + i + 1, 0);\n        for (int j = 0; j < k - 2; ++j)\n        \
    \    chain.add_edge(leaves + i, leaves + k + i * (k - 2) + j, 1);\n    }\n   \
    \ chain.solve(k);\n    for (int s = 0; s < leaves; ++s) {\n        assert(int(chain.nearest[s].size())\
    \ == k);\n        assert(chain.nearest[s].back() == std::make_pair(leaves + k\
    \ - 2, 0));\n        assert(!chain.has_path(s, leaves + k - 1));\n    }\n\n  \
    \  // Exhaust all three-vertex loopless digraphs with each edge absent, 0 or 1.\n\
    \    for (int code = 0; code < 729; ++code) {\n        ReportAndRun<long long>\
    \ g(3);\n        int digits = code;\n        for (int u = 0; u < 3; ++u)\n   \
    \         for (int v = 0; v < 3; ++v) if (u != v) {\n                if (int digit\
    \ = digits % 3) g.add_edge(u, v, digit - 1);\n                digits /= 3;\n \
    \           }\n        check(g);\n    }\n\n    std::mt19937 rng(880301);\n   \
    \ for (int t = 0; t < 500; ++t) {\n        int n = 1 + rng() % 12, m = rng() %\
    \ (4 * n + 1);\n        ReportAndRun<long long> g(n);\n        for (int i = 0;\
    \ i < m; ++i) {\n            int u = rng() % n, v = rng() % n, w = rng() % 4;\n\
    \            g.add_edge(u, v, w);\n        }\n        check(g);\n    }\n}\n\n\
    int main() {\n    test();\n    int a, b;\n    std::cin >> a >> b;\n    std::cout\
    \ << a + b << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\n#include \"assumption.hpp\"\
    \n\n#include \"Graph/ReportAndRun.hpp\"\n\ntemplate<typename T>\nvoid check(ReportAndRun<T>\
    \ &rr) {\n    const int n = rr.n();\n    const T inf = std::numeric_limits<T>::max();\n\
    \    std::vector dis(n, std::vector<T>(n, inf));\n    std::vector hops(n, std::vector<int>(n));\n\
    \    for (int i = 0; i < n; ++i) dis[i][i] = 0;\n    for (const auto &e : rr.edges)\
    \ {\n        if (e.weight >= dis[e.from][e.to]) continue;\n        dis[e.from][e.to]\
    \ = e.weight;\n        hops[e.from][e.to] = 1;\n    }\n    for (int k = 0; k <\
    \ n; ++k)\n        for (int i = 0; i < n; ++i)\n            for (int j = 0; j\
    \ < n; ++j)\n                if (dis[i][k] != inf && dis[k][j] != inf) {\n   \
    \                 auto path = std::make_pair(dis[i][k] + dis[k][j], hops[i][k]\
    \ + hops[k][j]);\n                    if (path < std::make_pair(dis[i][j], hops[i][j]))\n\
    \                        std::tie(dis[i][j], hops[i][j]) = path;\n           \
    \     }\n    auto check_path = [&](int s, int t, bool found) {\n        assert(rr.has_path(s,\
    \ t) == found);\n        auto vertices = rr.path(s, t), edges = rr.path(s, t,\
    \ false);\n        if (!found) {\n            assert(vertices.empty() && edges.empty());\n\
    \            return;\n        }\n        assert(vertices.size() == edges.size()\
    \ + 1);\n        assert(vertices.front() == s && vertices.back() == t);\n    \
    \    assert(int(edges.size()) == hops[s][t]);\n        T cost = 0;\n        for\
    \ (int i = 0; i < int(edges.size()); ++i) {\n            const auto &e = rr.edge(edges[i]);\n\
    \            assert(e.from == vertices[i] && e.to == vertices[i + 1]);\n     \
    \       cost += e.weight;\n        }\n        assert(cost == dis[s][t]);\n   \
    \ };\n    rr.solve();\n    assert(rr.dis == dis);\n    for (int s = 0; s < n;\
    \ ++s)\n        for (int t = 0; t < n; ++t) check_path(s, t, dis[s][t] != inf);\n\
    \    std::vector<std::vector<std::pair<int, T>>> expected(n);\n    for (int s\
    \ = 0; s < n; ++s) {\n        for (int v = 0; v < n; ++v)\n            if (dis[s][v]\
    \ != inf) expected[s].emplace_back(v, dis[s][v]);\n        std::ranges::sort(expected[s],\
    \ {}, [&](const auto &entry) {\n            int v = entry.first;\n           \
    \ return std::tuple(dis[s][v], hops[s][v], v);\n        });\n    }\n    for (int\
    \ k = n + 1; k >= 0; --k) {\n        for (auto &row : expected) if (int(row.size())\
    \ > k) row.resize(k);\n        rr.solve(k);\n        assert(rr.nearest == expected\
    \ && rr.dis.empty() && rr.parent_edge.empty());\n        for (int s = 0; s < n;\
    \ ++s) {\n            std::vector<bool> selected(n);\n            for (auto [v,\
    \ d] : expected[s]) selected[v] = true;\n            for (int t = 0; t < n; ++t)\
    \ check_path(s, t, selected[t]);\n        }\n    }\n}\n\nvoid test() {\n    ReportAndRun<long\
    \ long> empty(0), single(1);\n    check(empty);\n    check(single);\n\n    //\
    \ Keep original edge IDs, even after switching modes and adding a shortcut.\n\
    \    ReportAndRun<int> rr(4);\n    rr.add_edge(0, 1, 9);\n    rr.add_edge(0, 1,\
    \ 1);\n    rr.add_edge(1, 2, 0);\n    rr.add_edge(2, 3, 0);\n    rr.solve(3);\n\
    \    assert((rr.path(0, 2, false) == std::vector<int>{1, 2}));\n    assert(!rr.has_path(0,\
    \ 3));\n    rr.solve();\n    assert((rr.path(0, 3, false) == std::vector<int>{1,\
    \ 2, 3}));\n    rr.add_edge(0, 3, 1);\n    rr.solve();\n    assert(rr.parent_edge[0][3]\
    \ == 4 && rr.path(0, 3, false) == std::vector<int>{4});\n\n    // Two hubs, a\
    \ zero-weight cycle, parallel edges and an isolated vertex.\n    ReportAndRun<long\
    \ long> hubs(13);\n    for (int i = 2; i < 12; ++i) {\n        hubs.add_edge(0,\
    \ i, i % 2);\n        hubs.add_edge(i, 1, 0);\n    }\n    hubs.add_edge(1, 0,\
    \ 0);\n    hubs.add_edge(0, 2, 3);\n    hubs.add_edge(1, 1, 0);\n    check(hubs);\n\
    \n    // Parallel edges count once. Break a weight tie by vertex id even after\n\
    \    // a zero-weight prefix.\n    ReportAndRun<long long> cutoff(8);\n    cutoff.add_edge(7,\
    \ 6, 0);\n    cutoff.add_edge(6, 6, 0);\n    cutoff.add_edge(6, 5, 7);\n    cutoff.add_edge(6,\
    \ 5, 0);\n    cutoff.add_edge(6, 5, 0);\n    for (int v = 4; v >= 0; --v) cutoff.add_edge(6,\
    \ v, 1);\n    cutoff.solve(4);\n    assert((cutoff.path(7, 5, false) == std::vector<int>{0,\
    \ 3}));\n    assert((cutoff.path(7, 0, false) == std::vector<int>{0, 9}));\n \
    \   assert(!cutoff.has_path(7, 1));\n    check(cutoff);\n\n    ReportAndRun<long\
    \ long> wide(3);\n    wide.add_edge(0, 1, 2000000000);\n    wide.add_edge(1, 2,\
    \ 2000000000);\n    check(wide);\n\n    // After the zero cycle is settled, reports\
    \ can cross several vertices\n    // in one round. A later report can also change\
    \ just the target ID.\n    auto dependencies = []<typename T>(T w) {\n       \
    \ ReportAndRun<T> g(13);\n        for (int u = 0; u < 8; ++u) {\n            g.add_edge(u,\
    \ (u + 1) % 8, 0);\n            g.add_edge(u, 11, w * (u + 2));\n        }\n \
    \       g.add_edge(0, 4, 0);\n        g.add_edge(1, 10, w);\n        g.add_edge(4,\
    \ 9, w);\n        g.add_edge(7, 8, w);\n        // Cross bit_width(13) = 4 without\
    \ changing any path from the cycle.\n        for (int v = 0; v < 4; ++v) g.add_edge(12,\
    \ v, 0);\n        check(g);\n        g.solve(9);\n        assert((g.path(0, 9)\
    \ == std::vector<int>{0, 4, 9}));\n        assert((g.path(2, 9) == std::vector<int>{2,\
    \ 3, 4, 9}));\n        auto row = g.nearest[0];\n        auto path = g.path(2,\
    \ 9, false);\n        g.add_edge(12, 4, 0);\n        check(g);\n        g.solve(9);\n\
    \        assert(g.nearest[0] == row && g.path(2, 9, false) == path);\n    };\n\
    \    dependencies(1LL << 55);\n    dependencies(0.25);\n    dependencies(0.25L);\n\
    \n    // A detour overflows int even though every finite shortest distance fits.\n\
    \    ReportAndRun<int> large(4);\n    int inf = std::numeric_limits<int>::max();\n\
    \    large.add_edge(0, 1, inf - 5);\n    large.add_edge(1, 2, 10);\n    large.add_edge(0,\
    \ 2, inf - 1);\n    large.solve();\n    assert((large.dis[0] == std::vector<int>{0,\
    \ inf - 5, inf - 1, inf}));\n    for (int loops : {0, 5}) {\n        for (int\
    \ j = 0; j < loops; ++j) large.add_edge(0, 0, 0);\n        large.solve(4);\n \
    \       assert((large.nearest[0] == std::vector<std::pair<int, int>>{\n      \
    \      {0, 0}, {1, inf - 5}, {2, inf - 1}}));\n    }\n\n    // Fixed k must also\
    \ work on inputs too large for an n-by-n table.\n    const int big_n = 20000;\n\
    \    ReportAndRun<int> cycle(big_n), star(big_n);\n    for (int i = 0; i < big_n;\
    \ ++i) {\n        cycle.add_edge(i, (i + 1) % big_n, 0);\n        if (i > 0) {\n\
    \            star.add_edge(0, i, 0);\n            star.add_edge(i, 0, 0);\n  \
    \      }\n    }\n    cycle.solve(3);\n    star.solve(3);\n    for (int s = 0;\
    \ s < big_n; ++s) {\n        assert((cycle.nearest[s] == std::vector<std::pair<int,\
    \ int>>{\n            {s, 0}, {(s + 1) % big_n, 0}, {(s + 2) % big_n, 0}}));\n\
    \        assert((star.nearest[s] == std::vector<std::pair<int, int>>{\n      \
    \      {s, 0}, {s == 0 ? 1 : 0, 0}, {s <= 1 ? 2 : 1, 0}}));\n        assert((cycle.path(s,\
    \ (s + 2) % big_n) == std::vector<int>{s, (s + 1) % big_n, (s + 2) % big_n}));\n\
    \        if (s >= 2) assert((star.path(s, 1) == std::vector<int>{s, 0, 1}));\n\
    \    }\n\n    // Many sources share a zero chain of high-outdegree vertices. Scanning\n\
    \    // the outgoing edges of every settled vertex would cost Theta(k^4).\n  \
    \  const int k = 64, leaves = k * k;\n    ReportAndRun<int> chain(leaves + k +\
    \ (k - 1) * (k - 2));\n    for (int s = 0; s < leaves; ++s) chain.add_edge(s,\
    \ leaves, 0);\n    for (int i = 0; i < k - 1; ++i) {\n        chain.add_edge(leaves\
    \ + i, leaves + i + 1, 0);\n        for (int j = 0; j < k - 2; ++j)\n        \
    \    chain.add_edge(leaves + i, leaves + k + i * (k - 2) + j, 1);\n    }\n   \
    \ chain.solve(k);\n    for (int s = 0; s < leaves; ++s) {\n        assert(int(chain.nearest[s].size())\
    \ == k);\n        assert(chain.nearest[s].back() == std::make_pair(leaves + k\
    \ - 2, 0));\n        assert(!chain.has_path(s, leaves + k - 1));\n    }\n\n  \
    \  // Exhaust all three-vertex loopless digraphs with each edge absent, 0 or 1.\n\
    \    for (int code = 0; code < 729; ++code) {\n        ReportAndRun<long long>\
    \ g(3);\n        int digits = code;\n        for (int u = 0; u < 3; ++u)\n   \
    \         for (int v = 0; v < 3; ++v) if (u != v) {\n                if (int digit\
    \ = digits % 3) g.add_edge(u, v, digit - 1);\n                digits /= 3;\n \
    \           }\n        check(g);\n    }\n\n    std::mt19937 rng(880301);\n   \
    \ for (int t = 0; t < 500; ++t) {\n        int n = 1 + rng() % 12, m = rng() %\
    \ (4 * n + 1);\n        ReportAndRun<long long> g(n);\n        for (int i = 0;\
    \ i < m; ++i) {\n            int u = rng() % n, v = rng() % n, w = rng() % 4;\n\
    \            g.add_edge(u, v, w);\n        }\n        check(g);\n    }\n}\n\n\
    int main() {\n    test();\n    int a, b;\n    std::cin >> a >> b;\n    std::cout\
    \ << a + b << '\\n';\n}\n"
  dependsOn:
  - assumption.hpp
  - Graph/ReportAndRun.hpp
  - Graph/base.hpp
  isVerificationFile: true
  path: test/0_custom/ReportAndRun.test.cpp
  requiredBy: []
  timestamp: '2027-01-01 23:04:27+08:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/0_custom/ReportAndRun.test.cpp
layout: document
redirect_from:
- /verify/test/0_custom/ReportAndRun.test.cpp
- /verify/test/0_custom/ReportAndRun.test.cpp.html
title: test/0_custom/ReportAndRun.test.cpp
---
