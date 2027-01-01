---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Algebra/ValidOperation.hpp
    title: Algebra/ValidOperation.hpp
  - icon: ':heavy_check_mark:'
    path: Graph/UnifiedWeight.hpp
    title: Graph/UnifiedWeight.hpp
  - icon: ':heavy_check_mark:'
    path: Graph/base.hpp
    title: Graph/base.hpp
  - icon: ':question:'
    path: Numeric/Modint.hpp
    title: Numeric/Modint.hpp
  - icon: ':question:'
    path: Numeric/internal_math.hpp
    title: Numeric/internal_math.hpp
  - icon: ':heavy_check_mark:'
    path: Tree/Tree.hpp
    title: Tree/Tree.hpp
  - icon: ':heavy_check_mark:'
    path: Tree/all_direction_composition.hpp
    title: Tree/all_direction_composition.hpp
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
    PROBLEM: https://judge.yosupo.jp/problem/tree_path_composite_sum
    links:
    - https://judge.yosupo.jp/problem/tree_path_composite_sum
  bundledCode: "#line 1 \"test/1_library_checker/tree/tree_path_composite_sum.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/tree_path_composite_sum\"\n\
    #line 2 \"assumption.hpp\"\n\n#include <cassert>\n#include <bits/stdc++.h>\n#line\
    \ 3 \"test/1_library_checker/tree/tree_path_composite_sum.test.cpp\"\n\n#line\
    \ 2 \"Numeric/Modint.hpp\"\n\n// Reference: Atcoder Library https://github.com/atcoder/ac-library\n\
    #line 2 \"Numeric/internal_math.hpp\"\n// Reference: Atcoder Library https://github.com/atcoder/ac-library\n\
    \n#ifdef _MSC_VER\n#include <intrin.h>\n#endif\n\nnamespace internal {\nconstexpr\
    \ long long safe_mod(long long x, long long m) {\n    x %= m;\n    if (x < 0)\
    \ x += m;\n    return x;\n}\nconstexpr long long pow_mod_constexpr(long long x,\
    \ long long n, int m) {\n    if (m == 1) return 0;\n    unsigned int _m = (unsigned\
    \ int)(m);\n    unsigned long long r = 1;\n    unsigned long long y = safe_mod(x,\
    \ m);\n    while (n) {\n        if (n & 1) r = (r * y) % _m;\n        y = (y *\
    \ y) % _m;\n        n >>= 1;\n    }\n    return r;\n}\nconstexpr bool is_prime_constexpr(int\
    \ n) {\n    if (n <= 1) return false;\n    if (n == 2 || n == 7 || n == 61) return\
    \ true;\n    if (n % 2 == 0) return false;\n    long long d = n - 1;\n    while\
    \ (d % 2 == 0) d /= 2;\n    constexpr long long bases[3] = {2, 7, 61};\n    for\
    \ (long long a : bases) {\n        long long t = d;\n        long long y = pow_mod_constexpr(a,\
    \ t, n);\n        while (t != n - 1 && y != 1 && y != n - 1)\n            y =\
    \ y * y % n, t <<= 1;\n        if (y != n - 1 && t % 2 == 0)\n            return\
    \ false;\n    }\n    return true;\n}\ntemplate <int n> constexpr bool is_prime\
    \ = is_prime_constexpr(n);\nconstexpr std::pair<long long, long long> inv_gcd(long\
    \ long a, long long b) {\n    a = safe_mod(a, b);\n    if (a == 0) return {b,\
    \ 0};\n    long long s = b, t = a, m0 = 0, m1 = 1;\n    while (t) {\n        long\
    \ long u = s / t;\n        s -= t * u, m0 -= m1 * u;\n        auto tmp = s;\n\
    \        s = t, t = tmp, tmp = m0, m0 = m1, m1 = tmp;\n    }\n    if (m0 < 0)\
    \ m0 += b / s;\n    return {s, m0};\n}\n}  // namespace internal\n\nnamespace\
    \ internal {\n#ifndef _MSC_VER\n    template <class T>\n        using is_signed_int128\
    \ =\n        typename std::conditional<std::is_same<T, __int128_t>::value ||\n\
    \        std::is_same<T, __int128>::value,\n        std::true_type,\n        std::false_type>::type;\n\
    \    template <class T>\n        using is_unsigned_int128 =\n        typename\
    \ std::conditional<std::is_same<T, __uint128_t>::value ||\n        std::is_same<T,\
    \ unsigned __int128>::value,\n        std::true_type,\n        std::false_type>::type;\n\
    \    template <class T>\n        using make_unsigned_int128 =\n        typename\
    \ std::conditional<std::is_same<T, __int128_t>::value,\n                 __uint128_t,\n\
    \                 unsigned __int128>;\n    template <class T>\n        using is_integral\
    \ = typename std::conditional<std::is_integral<T>::value ||\n        is_signed_int128<T>::value\
    \ ||\n        is_unsigned_int128<T>::value,\n        std::true_type,\n       \
    \ std::false_type>::type;\n    template <class T>\n        using is_signed_int\
    \ = typename std::conditional<(is_integral<T>::value &&\n                std::is_signed<T>::value)\
    \ ||\n        is_signed_int128<T>::value,\n        std::true_type,\n        std::false_type>::type;\n\
    \    template <class T>\n        using is_unsigned_int =\n        typename std::conditional<(is_integral<T>::value\
    \ &&\n                std::is_unsigned<T>::value) ||\n        is_unsigned_int128<T>::value,\n\
    \        std::true_type,\n        std::false_type>::type;\n    template <class\
    \ T>\n        using to_unsigned = typename std::conditional<\n        is_signed_int128<T>::value,\n\
    \        make_unsigned_int128<T>,\n        typename std::conditional<std::is_signed<T>::value,\n\
    \        std::make_unsigned<T>,\n        std::common_type<T>>::type>::type;\n\
    #else\n    template <class T> using is_integral = typename std::is_integral<T>;\n\
    \    template <class T>\n        using is_signed_int =\n        typename std::conditional<is_integral<T>::value\
    \ && std::is_signed<T>::value,\n                 std::true_type,\n           \
    \      std::false_type>::type;\n    template <class T>\n        using is_unsigned_int\
    \ =\n        typename std::conditional<is_integral<T>::value &&\n        std::is_unsigned<T>::value,\n\
    \        std::true_type,\n        std::false_type>::type;\n    template <class\
    \ T>\n        using to_unsigned = typename std::conditional<is_signed_int<T>::value,\n\
    \              std::make_unsigned<T>,\n              std::common_type<T>>::type;\n\
    #endif\n    template <class T> using is_signed_int_t = std::enable_if_t<is_signed_int<T>::value>;\n\
    \    template <class T> using is_unsigned_int_t = std::enable_if_t<is_unsigned_int<T>::value>;\n\
    \    template <class T> using to_unsigned_t = typename to_unsigned<T>::type;\n\
    \    struct modint_base {};\n    struct static_modint_base : modint_base {};\n\
    \    template <class T> using is_modint = std::is_base_of<modint_base, T>;\n \
    \   template <class T> using is_modint_t = std::enable_if_t<is_modint<T>::value>;\n\
    }  // namespace internal\n#line 5 \"Numeric/Modint.hpp\"\n\ntemplate <int m, std::enable_if_t<(1\
    \ <= m)>* = nullptr>\nstruct static_modint : internal::static_modint_base {\n\
    \    using mint = static_modint;\n\n  public:\n    static constexpr int mod()\
    \ { return m; }\n    static mint raw(int v) {\n        mint x;\n        x._v =\
    \ v;\n        return x;\n    }\n\n    static_modint() : _v(0) {}\n    template\
    \ <class T, internal::is_signed_int_t<T>* = nullptr>\n    static_modint(T v) {\n\
    \        long long x = (long long)(v % (long long)(umod()));\n        if (x <\
    \ 0) x += umod();\n        _v = (unsigned int)(x);\n    }\n    template <class\
    \ T, internal::is_unsigned_int_t<T>* = nullptr>\n    static_modint(T v) {\n  \
    \      _v = (unsigned int)(v % umod());\n    }\n\n    unsigned int val() const\
    \ { return _v; }\n\n    mint& operator++() {\n        _v++;\n        if (_v ==\
    \ umod()) _v = 0;\n        return *this;\n    }\n    mint& operator--() {\n  \
    \      if (_v == 0) _v = umod();\n        _v--;\n        return *this;\n    }\n\
    \    mint operator++(int) {\n        mint result = *this;\n        ++*this;\n\
    \        return result;\n    }\n    mint operator--(int) {\n        mint result\
    \ = *this;\n        --*this;\n        return result;\n    }\n\n    mint& operator+=(const\
    \ mint& rhs) {\n        _v += rhs._v;\n        if (_v >= umod()) _v -= umod();\n\
    \        return *this;\n    }\n    mint& operator-=(const mint& rhs) {\n     \
    \   _v -= rhs._v;\n        if (_v >= umod()) _v += umod();\n        return *this;\n\
    \    }\n    mint& operator*=(const mint& rhs) {\n        unsigned long long z\
    \ = _v;\n        z *= rhs._v;\n        _v = (unsigned int)(z % umod());\n    \
    \    return *this;\n    }\n    mint& operator/=(const mint& rhs) { return *this\
    \ = *this * rhs.inv(); }\n\n    mint operator+() const { return *this; }\n   \
    \ mint operator-() const { return mint() - *this; }\n\n    mint pow(long long\
    \ n) const {\n        assert(0 <= n);\n        mint x = *this, r = 1;\n      \
    \  while (n) {\n            if (n & 1) r *= x;\n            x *= x;\n        \
    \    n >>= 1;\n        }\n        return r;\n    }\n    mint inv() const {\n \
    \       if (prime) {\n            assert(_v);\n            return pow(umod() -\
    \ 2);\n        } else {\n            auto eg = internal::inv_gcd(_v, m);\n   \
    \         assert(eg.first == 1);\n            return eg.second;\n        }\n \
    \   }\n\n    friend mint operator+(const mint& lhs, const mint& rhs) {\n     \
    \   return mint(lhs) += rhs;\n    }\n    friend mint operator-(const mint& lhs,\
    \ const mint& rhs) {\n        return mint(lhs) -= rhs;\n    }\n    friend mint\
    \ operator*(const mint& lhs, const mint& rhs) {\n        return mint(lhs) *= rhs;\n\
    \    }\n    friend mint operator/(const mint& lhs, const mint& rhs) {\n      \
    \  return mint(lhs) /= rhs;\n    }\n    friend bool operator==(const mint& lhs,\
    \ const mint& rhs) {\n        return lhs._v == rhs._v;\n    }\n    friend bool\
    \ operator!=(const mint& lhs, const mint& rhs) {\n        return lhs._v != rhs._v;\n\
    \    }\n    friend std::strong_ordering operator<=>(const mint& lhs, const mint&\
    \ rhs) {\n        return lhs._v <=> rhs._v;\n    }\n    friend std::ostream& operator<<(std::ostream&\
    \ os, const mint& v) {\n        os << v._v;\n        return os;\n    }\n    friend\
    \ std::istream& operator>>(std::istream& is, mint& v) {\n        long long x;\n\
    \        is >> x;\n        x %= (long long)(umod());\n        if (x < 0) x +=\
    \ umod();\n        v._v = (unsigned int)(x);\n        return is;\n    }\n\n  private:\n\
    \    unsigned int _v;\n    static constexpr unsigned int umod() { return m; }\n\
    \    static constexpr bool prime = internal::is_prime<m>;\n};\n\nusing modint998244353\
    \ = static_modint<998244353>;\nusing modint1000000007 = static_modint<1000000007>;\n\
    #line 2 \"Tree/all_direction_composition.hpp\"\n\n#line 2 \"Tree/Tree.hpp\"\n\n\
    #line 2 \"Graph/base.hpp\"\n\ntemplate<typename W>\nstruct edge_data {\n    int\
    \ from, to;\n    W weight;\n    edge_data() = default;\n    edge_data(int u, int\
    \ v, const W &w) : from(u), to(v), weight(w) {}\n};\ntemplate<>\nstruct edge_data<void>\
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
    \        });\n        return res;\n    }\n};\n#line 6 \"Tree/all_direction_composition.hpp\"\
    \n\ntemplate<typename Edge, typename Vertex>\nrequires (!std::is_void_v<Edge>\
    \ && !std::is_void_v<Vertex> && AddableUnifiedWeight<Edge, Vertex>)\nstd::vector<Vertex>\
    \ all_direction_composition(Tree<Edge, Vertex> &tree) {\n    std::vector<Vertex>\
    \ dp(tree.n()), recv(tree.n());\n    if (tree.current_root == -1) tree.traverse();\
    \ \n    tree.postdfs([&](int u) {\n        for (auto [v, eid] : tree[u])\n   \
    \         if (v != tree.parent(u)) {\n                dp[v] = dp[v] + tree.edge(eid).weight;\n\
    \                dp[u] = dp[u] + dp[v];\n            }\n        dp[u] = dp[u]\
    \ + tree.vertex(u);\n    });\n    if constexpr (Subtractable<Vertex, Vertex>)\
    \ {\n        tree.predfs([&](int u) {\n            if (tree.parent(u) != u) {\n\
    \                recv[u] = recv[tree.parent(u)] - dp[u];\n                recv[u]\
    \ = recv[u] + tree.parent_edge(u).weight;\n            }\n            for (auto\
    \ [v, eid] : tree[u])\n                if (v != tree.parent(u))\n            \
    \        recv[u] = recv[u] + dp[v];\n            recv[u] = recv[u] + tree.vertex(u);\
    \ \n        });\n    }\n    else {\n        tree.predfs([&](int u) {\n       \
    \     if (tree.parent(u) != u)\n                recv[u] = recv[u] + tree.parent_edge(u).weight;\n\
    \            recv[u] = recv[u] + tree.vertex(u); \n            for (auto [v, eid]\
    \ : tree[u])\n                if (v != tree.parent(u)) {\n                   \
    \ recv[v] = recv[u];\n                    recv[u] = recv[u] + dp[v];\n       \
    \         }\n            Vertex sum = Vertex(); \n            for (auto [v, eid]\
    \ : tree[u] | std::views::reverse)\n                if (v != tree.parent(u)) {\n\
    \                    recv[v] = recv[v] + sum;\n                    sum = dp[v]\
    \ + sum;\n                }\n        });\n    }\n    return recv;\n}\n#line 6\
    \ \"test/1_library_checker/tree/tree_path_composite_sum.test.cpp\"\n\nusing mint\
    \ = modint998244353;\n\nstruct EdgeWeight {\n    mint a, b;\n    EdgeWeight(mint\
    \ _a = 0, mint _b = 0): a(_a), b(_b) {}\n    friend std::istream& operator>>(std::istream&\
    \ is, EdgeWeight &v) {\n        is >> v.a >> v.b;\n        return is;\n    }\n\
    };\n\nstruct VertexWeight {\n    mint val, sz;\n    VertexWeight(mint _v = 0,\
    \ mint _sz = 0): val(_v), sz(_sz) {}\n    VertexWeight operator+(const EdgeWeight\
    \ &rhs) const {\n        return VertexWeight(rhs.a * val + rhs.b * sz, sz);\n\
    \    }\n    VertexWeight operator+(const VertexWeight &rhs) const {\n        return\
    \ VertexWeight(val + rhs.val, sz + rhs.sz);\n    }\n    friend std::ostream& operator<<(std::ostream&\
    \ os, const VertexWeight &v) {\n        os << v.val;\n        return os;\n   \
    \ }\n    friend std::istream& operator>>(std::istream& is, VertexWeight &v) {\n\
    \        is >> v.val;\n        v.sz = 1;\n        return is;\n    }\n};\n\nint\
    \ main() {\n    std::ios::sync_with_stdio(0), std::cin.tie(0);\n    int n;\n \
    \   std::cin >> n;\n    Tree<EdgeWeight, VertexWeight> tree(n);\n    std::vector<VertexWeight>\
    \ arr(n);\n    for (auto &v : arr)\n        std::cin >> v;\n    tree.set_vertex_weight(arr);\n\
    \    for (int i = 1; i < n; ++i) {\n        int u, v;\n        EdgeWeight w;\n\
    \        std::cin >> u >> v >> w;\n        tree.add_edge(u, v, w);\n    }\n  \
    \  auto res = all_direction_composition(tree);\n    for (int i = 0; i < n; ++i)\n\
    \        std::cout << res[i] << \" \\n\"[i + 1 == n];\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/tree_path_composite_sum\"\
    \n#include \"assumption.hpp\"\n\n#include \"Numeric/Modint.hpp\"\n#include \"\
    Tree/all_direction_composition.hpp\"\n\nusing mint = modint998244353;\n\nstruct\
    \ EdgeWeight {\n    mint a, b;\n    EdgeWeight(mint _a = 0, mint _b = 0): a(_a),\
    \ b(_b) {}\n    friend std::istream& operator>>(std::istream& is, EdgeWeight &v)\
    \ {\n        is >> v.a >> v.b;\n        return is;\n    }\n};\n\nstruct VertexWeight\
    \ {\n    mint val, sz;\n    VertexWeight(mint _v = 0, mint _sz = 0): val(_v),\
    \ sz(_sz) {}\n    VertexWeight operator+(const EdgeWeight &rhs) const {\n    \
    \    return VertexWeight(rhs.a * val + rhs.b * sz, sz);\n    }\n    VertexWeight\
    \ operator+(const VertexWeight &rhs) const {\n        return VertexWeight(val\
    \ + rhs.val, sz + rhs.sz);\n    }\n    friend std::ostream& operator<<(std::ostream&\
    \ os, const VertexWeight &v) {\n        os << v.val;\n        return os;\n   \
    \ }\n    friend std::istream& operator>>(std::istream& is, VertexWeight &v) {\n\
    \        is >> v.val;\n        v.sz = 1;\n        return is;\n    }\n};\n\nint\
    \ main() {\n    std::ios::sync_with_stdio(0), std::cin.tie(0);\n    int n;\n \
    \   std::cin >> n;\n    Tree<EdgeWeight, VertexWeight> tree(n);\n    std::vector<VertexWeight>\
    \ arr(n);\n    for (auto &v : arr)\n        std::cin >> v;\n    tree.set_vertex_weight(arr);\n\
    \    for (int i = 1; i < n; ++i) {\n        int u, v;\n        EdgeWeight w;\n\
    \        std::cin >> u >> v >> w;\n        tree.add_edge(u, v, w);\n    }\n  \
    \  auto res = all_direction_composition(tree);\n    for (int i = 0; i < n; ++i)\n\
    \        std::cout << res[i] << \" \\n\"[i + 1 == n];\n}\n"
  dependsOn:
  - assumption.hpp
  - Numeric/Modint.hpp
  - Numeric/internal_math.hpp
  - Tree/all_direction_composition.hpp
  - Tree/Tree.hpp
  - Graph/base.hpp
  - Graph/UnifiedWeight.hpp
  - Algebra/ValidOperation.hpp
  isVerificationFile: true
  path: test/1_library_checker/tree/tree_path_composite_sum.test.cpp
  requiredBy: []
  timestamp: '2026-11-07 14:46:12+08:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/1_library_checker/tree/tree_path_composite_sum.test.cpp
layout: document
redirect_from:
- /verify/test/1_library_checker/tree/tree_path_composite_sum.test.cpp
- /verify/test/1_library_checker/tree/tree_path_composite_sum.test.cpp.html
title: test/1_library_checker/tree/tree_path_composite_sum.test.cpp
---
