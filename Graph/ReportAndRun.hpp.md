---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Graph/base.hpp
    title: Graph/base.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/0_custom/ReportAndRun.test.cpp
    title: test/0_custom/ReportAndRun.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Graph/ReportAndRun.hpp\"\n\n#line 2 \"Graph/base.hpp\"\n\
    \ntemplate<typename W>\nstruct edge_data {\n    int from, to;\n    W weight;\n\
    \    edge_data() = default;\n    edge_data(int u, int v, const W &w) : from(u),\
    \ to(v), weight(w) {}\n};\ntemplate<>\nstruct edge_data<void> { \n    int from,\
    \ to; \n    edge_data() = default;\n    edge_data(int u, int v) : from(u), to(v)\
    \ {}\n};\n\ntemplate<bool directed = true, typename Edge = void, typename Vertex\
    \ = void>\nclass Graph {\npublic:\n    static constexpr bool is_directed = directed;\n\
    \    static constexpr bool hasEdgeWeight = !std::is_same_v<Edge, void>;\n    static\
    \ constexpr bool hasVertexWeight = !std::is_same_v<Vertex, void>;\n    static\
    \ constexpr bool hasEdgeWeightReverse = requires(Edge v) { v.reverse(); };\n \
    \   using edge_value_type = Edge;\n    using vertex_value_type = Vertex;\n   \
    \ struct Empty {};\n    struct edge_v : public edge_data<Edge> {\n        using\
    \ edge_data<Edge>::edge_data;\n        template <typename OtherEdge>\n       \
    \ edge_v(const OtherEdge &other) requires(hasEdgeWeight && requires(OtherEdge\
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
    \       }\n        std::ranges::reverse(res);\n        return res;\n    }\n};\n"
  code: "#pragma once\n\n#include \"Graph/base.hpp\"\n\n// Kawarabayashi & Kohara,\
    \ Report-and-Run (arXiv:2612.03886v1).\n// Nonnegative weights, exact addition.\
    \ Reserve numeric_limits<T>::max() for infinity.\ntemplate<typename T>\nclass\
    \ ReportAndRun : public Graph<true, T> {\n    using super = Graph<true, T>;\n\
    \    inline static const T inf = std::numeric_limits<T>::max();\n    struct Label\
    \ {\n        T dist;\n        int hops, v, last;\n        auto key() const { return\
    \ std::tie(dist, hops, v); }\n    };\n    std::vector<std::unordered_map<int,\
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
    \       }\n        std::ranges::reverse(res);\n        return res;\n    }\n};\n"
  dependsOn:
  - Graph/base.hpp
  isVerificationFile: false
  path: Graph/ReportAndRun.hpp
  requiredBy: []
  timestamp: '2027-01-01 23:04:27+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/0_custom/ReportAndRun.test.cpp
documentation_of: Graph/ReportAndRun.hpp
layout: document
title: Report-and-Run
---

Find the nearest reachable vertices from every source in a directed graph with nonnegative weights. The source counts as the first vertex. Ties prefer fewer edges, then a smaller target ID. Arithmetic must preserve the order of path lengths under addition. In particular, rounding floating-point sums can affect this order. Reserve `numeric_limits<T>::max()` for infinity.

```cpp
ReportAndRun<long long> g(4);
g.add_edge(0, 1, 3);
g.add_edge(1, 2, 0);
g.add_edge(0, 3, 5);
g.solve(3);                  // nearest[0] = { {0, 0}, {1, 3}, {2, 3} }
auto p = g.path(0, 2);       // {0, 1, 2}
auto e = g.path(0, 2, false); // {0, 1}, original edge IDs
g.solve();                   // dis[0][3] = 5, parent_edge[0][3] = 2
```

Each call replaces the previous results. After `solve(k)`, `has_path(s,t)` tests membership in `nearest[s]`. The path is empty for omitted or unreachable targets. With `solve()`, the two dense matrices contain all distances and last edges, using $-1$ for a missing edge.

## Complexity

Let $D$ be the maximum out-degree, counting parallel arcs and self-loops. For $1\le k\le n$, both modes use the same [Report-and-Run](https://arxiv.org/abs/2612.03886) rounds. Only the scheduling of additional reports changes.

| Condition | Scheduling | Time | Space |
| --- | --- | --- | --- |
| $D\le\lfloor\log_2 n\rfloor+1$ | Decreasing stacks and a LIFO worklist | $O(k(n+m)(1+D))$ | $O(m+nk(1+D))$ |
| Larger $D$ | One pending label per source in `std::set` | $O(k(n+m)\log(n+1))$ | $O(m+nk)$ |

For constant maximum out-degree, time and space are $O(nk)$ even if the in-degree is unbounded. Sparse rows assume average constant-time hashing. For `solve()`, substitute $k=n$ and use direct indexing. The cutoff is `std::bit_width(unsigned(n))` to balance the two time bounds. No operation depends on the bit width of a distance.

Requests above $n$ are capped at $n$. A request for zero returns $n$ empty rows.

## Report and Run

At the start of round $r$, let $S_s$ contain the first $r$ vertices from $s$ or all reachable vertices if fewer. A cursor on each arc $s\to u$ skips entries of the ordered list of $u$ that are already in $S_s$.

- If the cursor finds $t$, prepend the arc to the stored path from $u$ to $t$ and offer that path to $s$.
- If the cursor reaches the end and both lists have length $r$, then $S_s=S_u$. Register $s$ to receive additional reports from $u$.
- Otherwise the arc has no new target to offer.

An additional report sends the last edge $x\to t$ of the current candidate at $u$. If $x$ is settled at $s$, append that edge to the stored path from $s$ to $x$. This gives a fixed candidate key for each source and last edge. All sources settle their best candidates together after reporting finishes.

To see why these reports suffice, follow a minimum-hop shortest path to the true next target $t$ of $s$. For its first arc $s\to u$, every vertex ranked before $t$ at $u$ is already in $S_s$, since prepending the arc preserves the order. If $t$ is settled at $u$, the cursor finds it. Otherwise $S_s=S_u$ and $t$ is next at $u$. Any optimal path from $u$ to $t$ gives an optimal path after prepending the arc. Its last edge starts at a vertex already settled at $s$, since every proper prefix has a smaller (distance, hops) pair. This also proves that the stored last edges reconstruct a shortest path.

## Scheduling

Each cursor advances at most $k$ times in total. In stack mode an offer must strictly improve the top. An entry leaves the stack only when its target is settled, so the same key for that target cannot be pushed again. Per source there are at most $kD$ initial candidate keys from its outgoing cursors and at most $kD$ additional keys from edges leaving its settled vertices. Each push and the first activation in a round can cause one scan of the source's incoming dependencies. Summing over sources gives the stated bound.

In ordered mode, process pending sources by (distance, hops). Along the chain of reports establishing a true next answer, this pair strictly increases even on zero-weight arcs. The smallest true answer still awaiting a report must therefore already have its exact candidate, including the target ID. Since all candidates represent actual paths, the minimum pending pair is final. Each source sends at most one report per round and each dependency is scanned at most once, with $O(\log(n+1))$ time per set update.
