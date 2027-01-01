#pragma once

#include "Graph/base.hpp"

// Kawarabayashi & Kohara, Report-and-Run (arXiv:2612.03886v1).
// Nonnegative weights, exact addition. Reserve numeric_limits<T>::max() for infinity.
template<typename T>
class ReportAndRun : public Graph<true, T> {
    using super = Graph<true, T>;
    inline static const T inf = std::numeric_limits<T>::max();
    struct Label {
        T dist;
        int hops, v, last;
        auto key() const { return std::tie(dist, hops, v); }
    };
    std::vector<std::unordered_map<int, int>> sparse_parent;

    // Use the parent table for ranks until all rounds are complete.
    auto run(int k, auto &rank) const {
        int n = this->n();
        auto index = [&](int s, int v) {
            if constexpr (requires { rank[s].find(v); }) {
                auto it = rank[s].find(v);
                return it == rank[s].end() ? -1 : it->second;
            } else return rank[s][v];
        };
        std::vector<std::vector<Label>> order(n), stack(n);
        for (int s = 0; s < n; ++s) {
            rank[s][s] = 0;
            order[s].push_back({T(0), 0, s, -1});
        }
        if (k <= 1) return order;

        const int limit = std::bit_width(unsigned(n));
        bool ordered = std::ranges::any_of(this->G, [=](const auto &adj) {
            return int(adj.size()) > limit;
        });
        std::vector<std::vector<int>> in(n);
        std::vector<int> ptr(this->m()), q;
        std::set<std::tuple<T, int, int>> pending;
        auto priority = [&](int s) {
            const auto &a = stack[s].back();
            return std::tuple(a.dist, a.hops, s);
        };
        auto schedule = [&](int s) {
            if (ordered) pending.insert(priority(s));
            else q.push_back(s);
        };
        auto offer = [&](int s, const Label &a, T w, int v, int last) {
            if constexpr (std::numeric_limits<T>::is_integer)
                if (w >= inf - a.dist) return;
            Label b{T(a.dist + w), a.hops + 1, v, last};
            auto &h = stack[s];
            if (b.dist >= inf || (!h.empty() && b.key() >= h.back().key())) return;
            if (ordered && !h.empty()) {
                pending.erase(priority(s));
                h.pop_back();
            }
            h.push_back(b);
            if (!in[s].empty()) schedule(s);
        };
        for (int r = 1; r < k; ++r) {
            for (auto &row : in) row.clear();
            for (int eid = 0; eid < this->m(); ++eid) {
                const auto &e = this->edge(eid);
                int s = e.from, u = e.to, &p = ptr[eid];
                assert(e.weight >= T(0));
                if (s == u || int(order[s].size()) < r) continue;
                while (p < int(order[u].size()) && index(s, order[u][p].v) != -1) ++p;
                if (p < int(order[u].size())) {
                    const auto &a = order[u][p];
                    offer(s, a, e.weight, a.v, a.last == -1 ? eid : a.last);
                } else if (p == r) {
                    // Equal settled sets. Report u's next candidate back to s.
                    if (in[u].empty() && !stack[u].empty()) schedule(u);
                    in[u].push_back(s);
                }
            }
            while (!q.empty() || !pending.empty()) {
                int u;
                if (ordered) {
                    u = std::get<2>(*pending.begin());
                    pending.erase(pending.begin());
                } else {
                    u = q.back();
                    q.pop_back();
                }
                // Extend a settled prefix by the reported last edge. Its key
                // is fixed, so it can enter each source's stack only once.
                int last = stack[u].back().last;
                const auto &e = this->edge(last);
                for (int s : in[u]) {
                    int i = index(s, e.from);
                    if (i != -1) offer(s, order[s][i], e.weight, e.to, last);
                }
            }
            bool advanced = false;
            for (int s = 0; s < n; ++s) if (!stack[s].empty()) {
                auto &h = stack[s];
                order[s].push_back(h.back());
                rank[s][h.back().v] = r;
                h.pop_back();
                while (!h.empty() && index(s, h.back().v) != -1) h.pop_back();
                advanced = true;
            }
            if (!advanced) break;
        }
        return order;
    }
public:
    using super::super;
    std::vector<std::vector<T>> dis;
    std::vector<std::vector<int>> parent_edge;
    std::vector<std::vector<std::pair<int, T>>> nearest;

    // All pairs. Same time bound as solve(n), with direct indexing.
    void solve() {
        nearest.clear();
        sparse_parent.clear();
        int n = this->n();
        dis.assign(n, std::vector<T>(n, inf));
        parent_edge.assign(n, std::vector<int>(n, -1));
        auto order = run(n, parent_edge);
        for (int s = 0; s < n; ++s)
            for (const auto &a : order[s]) {
                dis[s][a.v] = a.dist;
                parent_edge[s][a.v] = a.last;
            }
    }
    // First k reachable vertices including the source, by (distance, hops, vertex).
    // With average O(1) hashing and maximum out-degree D, time is
    // O(k(n+m)(1+min(D, log n))) for k >= 1.
    void solve(int k) {
        assert(k >= 0);
        int n = this->n();
        dis.clear();
        parent_edge.clear();
        nearest.clear();
        nearest.resize(n);
        sparse_parent.clear();
        sparse_parent.resize(n);
        if (k == 0) return;
        auto order = run(std::min(k, n), sparse_parent);
        for (int s = 0; s < n; ++s) {
            nearest[s].reserve(order[s].size());
            for (const auto &a : order[s]) {
                nearest[s].emplace_back(a.v, a.dist);
                sparse_parent[s][a.v] = a.last;
            }
        }
    }
    // After solve(k), only targets in nearest[s] have a stored path.
    bool has_path(int s, int t) const {
        if (!dis.empty()) return dis[s][t] != inf;
        return !sparse_parent.empty() && sparse_parent[s].contains(t);
    }
    // Return vertex IDs or original edge IDs in traversal order, {} if absent.
    std::vector<int> path(int s, int t, bool vertex = true) const {
        if (!has_path(s, t)) return {};
        std::vector<int> res;
        if (vertex) res.push_back(t);
        while (t != s) {
            int eid = dis.empty() ? sparse_parent[s].at(t) : parent_edge[s][t];
            t = this->edge(eid).from;
            res.push_back(vertex ? t : eid);
        }
        std::ranges::reverse(res);
        return res;
    }
};
