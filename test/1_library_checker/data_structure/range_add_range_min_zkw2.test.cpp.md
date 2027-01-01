---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Algebra/Acted_Monoid/min_v-add.hpp
    title: Algebra/Acted_Monoid/min_v-add.hpp
  - icon: ':heavy_check_mark:'
    path: Algebra/Monoid/min_v.hpp
    title: Algebra/Monoid/min_v.hpp
  - icon: ':heavy_check_mark:'
    path: Algebra/Tag/add_tag.hpp
    title: Algebra/Tag/add_tag.hpp
  - icon: ':heavy_check_mark:'
    path: Algebra/ValidOperation.hpp
    title: Algebra/ValidOperation.hpp
  - icon: ':heavy_check_mark:'
    path: Algebra/infinity.hpp
    title: Algebra/infinity.hpp
  - icon: ':heavy_check_mark:'
    path: DataStructure/ZkwSegmentTree.hpp
    title: Zkw Segment Tree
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
    PROBLEM: https://judge.yosupo.jp/problem/range_add_range_min
    links:
    - https://judge.yosupo.jp/problem/range_add_range_min
  bundledCode: "#line 1 \"test/1_library_checker/data_structure/range_add_range_min_zkw2.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/range_add_range_min\"\n#line\
    \ 2 \"assumption.hpp\"\n\n#include <cassert>\n#include <bits/stdc++.h>\n#line\
    \ 3 \"test/1_library_checker/data_structure/range_add_range_min_zkw2.test.cpp\"\
    \n\n#line 2 \"DataStructure/ZkwSegmentTree.hpp\"\n\n#line 2 \"Algebra/ValidOperation.hpp\"\
    \n\ntemplate <typename A, typename B>\nconcept Addable = !std::is_void_v<A> &&\
    \ !std::is_void_v<B> && requires(A a, B b) { a + b; };\n\ntemplate <typename A,\
    \ typename B>\nconcept Subtractable = !std::is_void_v<A> && !std::is_void_v<B>\
    \ && requires(A a, B b) { a - b; };\n\ntemplate <typename A, typename B>\nconcept\
    \ Multiplicable = !std::is_void_v<A> && !std::is_void_v<B> && requires(A a, B\
    \ b) { a * b; };\n\ntemplate <typename A, typename B>\nconcept AssignAddable =\
    \ !std::is_void_v<A> && !std::is_void_v<B> && requires(A a, B b) { a += b; };\n\
    \ntemplate <typename A, typename B>\nconcept AssignSubtractable = !std::is_void_v<A>\
    \ && !std::is_void_v<B> && requires(A a, B b) { a -= b; };\n#line 4 \"DataStructure/ZkwSegmentTree.hpp\"\
    \n\ntemplate<typename Value = int, typename Tag = void, bool pushdown = true>\n\
    class ZkwSegmentTree {\n    static constexpr bool hasTag = !std::is_same_v<Tag,\
    \ void>;\n    static_assert(pushdown || hasTag, \"Lazy tag must exist when pushdown\
    \ is false\");\n    static_assert(!hasTag || (AssignAddable<Value, Tag> && AssignAddable<Tag,\
    \ Tag>));\n    int n, sz, lg;\n    std::vector<Value> seg;\n    struct Empty {};\n\
    \    [[no_unique_address]] std::conditional_t<hasTag, std::vector<Tag>, Empty>\
    \ lazy;\n    using TagParam = std::conditional_t<hasTag, Tag, Empty>;\n    using\
    \ SearchTag = std::conditional_t<!pushdown, Tag, Empty>;\n\n    decltype(auto)\
    \ get_val(int rt) {\n        if constexpr (pushdown) return static_cast<const\
    \ Value&>(seg[rt]);\n        else {\n            Value res = seg[rt];\n      \
    \      res += lazy[rt];\n            return res;\n        }\n    }\n    decltype(auto)\
    \ search_val(int rt, const SearchTag &tag) {\n        if constexpr (pushdown)\
    \ return static_cast<const Value&>(seg[rt]);\n        else {\n            Value\
    \ res = get_val(rt);\n            res += tag;\n            return res;\n     \
    \   }\n    }\n    void give_tag(int rt, const TagParam &tag) requires (hasTag)\
    \ {\n        if constexpr (pushdown) seg[rt] += tag;\n        lazy[rt] += tag;\n\
    \    }\n    void push(int rt) requires (hasTag && pushdown) {\n        give_tag(rt\
    \ << 1, lazy[rt]);\n        give_tag(rt << 1 | 1, lazy[rt]);\n        lazy[rt]\
    \ = Tag();\n    }\n    void down(int p) requires (hasTag && pushdown) {\n    \
    \    p += n;\n        for (int h = lg; h > 0; --h)\n            push(p >> h);\n\
    \    }\n    void down(int l, int r) requires (hasTag && pushdown) {\n        l\
    \ += n, r += n;\n        for (int h = lg; h > 0; --h) {\n            int a = l\
    \ >> h, b = r >> h;\n            push(a);\n            if (a != b) push(b);\n\
    \        }\n    }\n    void up(int p) {\n        if constexpr (pushdown) {\n \
    \           seg[p] = seg[p << 1] + seg[p << 1 | 1];\n            if constexpr\
    \ (hasTag) seg[p] += lazy[p];\n        }\n        else seg[p] = get_val(p << 1)\
    \ + get_val(p << 1 | 1);\n    }\n    void pull(int l, int r) requires (hasTag)\
    \ {\n        l += n, r += n - 1;\n        for (l >>= 1, r >>= 1; l != r; l >>=\
    \ 1, r >>= 1)\n            up(l), up(r);\n        for (; l >= 1; l >>= 1)\n  \
    \          up(l);\n    }\n    TagParam tag_prod(int p) requires (!pushdown) {\n\
    \        TagParam res = Tag();\n        for (p += n; p >= 1; p >>= 1)\n      \
    \      res += lazy[p];\n        return res;\n    }\n\n    int descend_left(int\
    \ rt, const auto &condition) requires (pushdown) {\n        while (rt < n) {\n\
    \            if constexpr (hasTag) push(rt);\n            rt <<= 1;\n        \
    \    if (!condition(seg[rt])) ++rt;\n        }\n        return rt - n;\n    }\n\
    \    int descend_right(int rt, const auto &condition) requires (pushdown) {\n\
    \        while (rt < n) {\n            if constexpr (hasTag) push(rt);\n     \
    \       rt = rt << 1 | 1;\n            if (!condition(seg[rt])) --rt;\n      \
    \  }\n        return rt - n;\n    }\n    int range_left_search_iter(int L, int\
    \ R, const auto &condition) requires (pushdown) {\n        if constexpr (hasTag)\
    \ down(L, R - 1);\n        int right[32], rn = 0;\n        for (L += n, R += n;\
    \ L < R; L >>= 1, R >>= 1) {\n            if (L & 1) {\n                if (condition(seg[L]))\
    \ return descend_left(L, condition);\n                ++L;\n            }\n  \
    \          if (R & 1) right[rn++] = --R;\n        }\n        while (rn--)\n  \
    \          if (condition(seg[right[rn]]))\n                return descend_left(right[rn],\
    \ condition);\n        return -1;\n    }\n    int range_right_search_iter(int\
    \ L, int R, const auto &condition) requires (pushdown) {\n        if constexpr\
    \ (hasTag) down(L, R - 1);\n        int left[32], ln = 0;\n        for (L += n,\
    \ R += n; L < R; L >>= 1, R >>= 1) {\n            if (L & 1) left[ln++] = L++;\n\
    \            if (R & 1) {\n                --R;\n                if (condition(seg[R]))\
    \ return descend_right(R, condition);\n            }\n        }\n        while\
    \ (ln--)\n            if (condition(seg[left[ln]]))\n                return descend_right(left[ln],\
    \ condition);\n        return -1;\n    }\n    int range_left_search_rec(int L,\
    \ int R, int l, int r, int rt, const auto &condition, SearchTag tag) requires\
    \ (!pushdown) {\n        if (R <= l || r <= L) return R;\n        if (L <= l &&\
    \ r <= R && !condition(search_val(rt, tag))) return R;\n        if (r - l == 1)\
    \ return l;\n        tag += lazy[rt];\n        int mid = (l + r) >> 1;\n     \
    \   int res = range_left_search_rec(L, R, l, mid, rt << 1, condition, tag);\n\
    \        if (res != R) return res;\n        return range_left_search_rec(L, R,\
    \ mid, r, rt << 1 | 1, condition, tag);\n    }\n    int range_right_search_rec(int\
    \ L, int R, int l, int r, int rt, const auto &condition, SearchTag tag) requires\
    \ (!pushdown) {\n        if (R <= l || r <= L) return L - 1;\n        if (L <=\
    \ l && r <= R && !condition(search_val(rt, tag))) return L - 1;\n        if (r\
    \ - l == 1) return l;\n        tag += lazy[rt];\n        int mid = (l + r) >>\
    \ 1;\n        int res = range_right_search_rec(L, R, mid, r, rt << 1 | 1, condition,\
    \ tag);\n        if (res != L - 1) return res;\n        return range_right_search_rec(L,\
    \ R, l, mid, rt << 1, condition, tag);\n    }\n    void printnode(int rt) {\n\
    \        int l = rt, r = rt;\n        while (l < n) l <<= 1;\n        while (r\
    \ < n) r = r << 1 | 1;\n        l -= n, r -= n - 1;\n        std::cerr << rt <<\
    \ \" [\" << l << \", \" << r << \"): \";\n        if constexpr (hasTag) std::cerr\
    \ << \"val = \" << seg[rt] << \", tag = \" << lazy[rt];\n        else std::cerr\
    \ << seg[rt];\n        std::cerr << \"\\n\";\n    }\npublic:\n    ZkwSegmentTree(const\
    \ std::vector<Value> &data):\n        n(std::bit_ceil(data.size())), sz(data.size()),\
    \ lg(std::__lg(n)), seg(n << 1) {\n        if constexpr (hasTag) lazy.resize(n\
    \ << 1);\n        std::copy(data.begin(), data.end(), seg.begin() + n);\n    \
    \    for (int i = n - 1; i > 0; --i) up(i);\n    }\n    ZkwSegmentTree(int size):\n\
    \        n(std::bit_ceil((unsigned int)size)), sz(size), lg(std::__lg(n)), seg(n\
    \ << 1) {\n        if constexpr (hasTag) lazy.resize(n << 1);\n    }\n    Value\
    \ get(int x) {\n        assert(0 <= x && x < sz);\n        if constexpr (hasTag)\
    \ {\n            if constexpr (pushdown) down(x);\n            else {\n      \
    \          Value res = seg[x + n];\n                res += tag_prod(x);\n    \
    \            return res;\n            }\n        }\n        return seg[x + n];\n\
    \    }\n    Value all_prod() {\n        return get_val(1);\n    }\n    Value range_prod(int\
    \ l, int r) {\n        assert(0 <= l && r <= sz);\n        assert(l <= r);\n \
    \       if (l == r) return Value();\n        if constexpr (hasTag && pushdown)\n\
    \            down(l, r - 1);\n        Value resl = Value(), resr = Value();\n\
    \        int tl = l + n, tr = r + n - 1;\n        bool l_valid = false, r_valid\
    \ = false;\n        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {\n        \
    \    if (l & 1) resl = resl + get_val(l++), l_valid = true;\n            if (r\
    \ & 1) resr = get_val(--r) + resr, r_valid = true;\n            if constexpr (!pushdown)\
    \ {\n                tl >>= 1, tr >>= 1;\n                if (l_valid) resl +=\
    \ lazy[tl];\n                if (r_valid) resr += lazy[tr];\n            }\n \
    \       }\n        if constexpr (!pushdown) {\n            for (tl >>= 1, tr >>=\
    \ 1; tl >= 1; tl >>= 1, tr >>= 1) {\n                if (l_valid) resl += lazy[tl];\n\
    \                if (r_valid) resr += lazy[tr];\n            }\n        }\n  \
    \      return resl + resr;\n    }\n    void modify(int x, Value v) {\n       \
    \ assert(0 <= x && x < sz);\n        if constexpr (hasTag) {\n            if constexpr\
    \ (pushdown) down(x);\n            else {\n                static_assert(AssignSubtractable<Value,\
    \ Tag>);\n                v -= tag_prod(x);\n            }\n        }\n      \
    \  for (seg[x += n] = std::move(v); x > 1; up(x >>= 1));\n    }\n    void transform(int\
    \ x, const auto &func) {\n        assert(0 <= x && x < sz);\n        if constexpr\
    \ (hasTag && pushdown)\n            down(x);\n        for (func(seg[x += n]);\
    \ x > 1; up(x >>= 1));\n    }\n    void range_transform(int l, int r, const TagParam\
    \ &tag) requires (hasTag) {\n        assert(0 <= l && r <= sz);\n        assert(l\
    \ <= r);\n        if (l < r) {\n            if constexpr (pushdown)\n        \
    \        down(l, r - 1);\n            int tl = l, tr = r;\n            for (l\
    \ += n, r += n; l < r; l >>= 1, r >>= 1) {\n                if (l & 1) give_tag(l++,\
    \ tag);\n                if (r & 1) give_tag(--r, tag);\n            }\n     \
    \       pull(tl, tr);\n        }\n    }\n    int range_left_search(const auto\
    \ &condition, int l = -1, int r = -1) {\n        if (l == -1 && r == -1) l = 0,\
    \ r = sz;\n        assert(0 <= l && r <= sz);\n        assert(l <= r);\n     \
    \   if (l == r) return r;\n        if constexpr (pushdown) {\n            int\
    \ res = range_left_search_iter(l, r, condition);\n            return res == -1\
    \ ? r : res;\n        }\n        else return range_left_search_rec(l, r, 0, n,\
    \ 1, condition, SearchTag());\n    }\n    int range_right_search(const auto &condition,\
    \ int l = -1, int r = -1) {\n        if (l == -1 && r == -1) l = -1, r = sz -\
    \ 1;\n        ++l, ++r;\n        assert(0 <= l && r <= sz);\n        assert(l\
    \ <= r);\n        if (l == r) return l - 1;\n        if constexpr (pushdown) {\n\
    \            int res = range_right_search_iter(l, r, condition);\n           \
    \ return res == -1 ? l - 1 : res;\n        }\n        else return range_right_search_rec(l,\
    \ r, 0, n, 1, condition, SearchTag());\n    }\n    int descend(const auto &go_left)\
    \ {\n        int rt = 1;\n        SearchTag tag = SearchTag();\n        while\
    \ (rt < n) {\n            if constexpr (hasTag && pushdown) push(rt);\n      \
    \      if constexpr (!pushdown) tag += lazy[rt];\n            int lc = rt << 1,\
    \ rc = lc | 1;\n            rt = go_left(search_val(lc, tag), search_val(rc, tag))\
    \ ? lc : rc;\n        }\n        return rt - n;\n    }\n    void printinfo(int\
    \ l, int r) {\n        assert(0 <= l && r <= sz);\n        assert(l <= r);\n \
    \       std::cerr << \"\\e[1;33mInfo [\" << l << \", \" << r << \"):\\n\";\n \
    \       if (l < r) {\n            for (l += n, r += n; l < r; l >>= 1, r >>= 1)\
    \ {\n                if (l & 1) printnode(l++);\n                if (r & 1) printnode(--r);\n\
    \            }\n        }\n        std::cerr << \"\\e[0m\\n\";\n    }\n    void\
    \ printall() {\n        std::cerr << \"\\e[1;33mInfo all:\\n\";\n        for (int\
    \ i = 1; i < n + n; ++i)\n            printnode(i);\n        std::cerr << \"\\\
    e[0m\\n\";\n    }\n};\n#line 2 \"Algebra/Acted_Monoid/min_v-add.hpp\"\n\n#line\
    \ 2 \"Algebra/Monoid/min_v.hpp\"\n\n#line 2 \"Algebra/infinity.hpp\"\n\ntemplate<typename\
    \ T>\nstruct infinity_traits {\n    template<bool positive>\n    static constexpr\
    \ T value() {\n        static_assert(std::numeric_limits<T>::is_specialized);\n\
    \        if constexpr (std::is_same_v<T, bool>)\n            return positive;\n\
    \        else if constexpr (std::numeric_limits<T>::has_infinity)\n          \
    \  return positive ? std::numeric_limits<T>::infinity() : -std::numeric_limits<T>::infinity();\n\
    \        else if constexpr (positive)\n            return std::numeric_limits<T>::max()\
    \ / 2;\n        else\n            return std::numeric_limits<T>::lowest() / 2;\n\
    \    }\n};\n\ntemplate<typename T>\nrequires requires { std::tuple_size<T>::value;\
    \ }\nstruct infinity_traits<T> {\n    template<bool positive>\n    static constexpr\
    \ T value() {\n        return []<std::size_t... I>(std::index_sequence<I...>)\
    \ {\n            return T{infinity_traits<std::tuple_element_t<I, T>>::template\
    \ value<positive>()...};\n        }(std::make_index_sequence<std::tuple_size_v<T>>{});\n\
    \    }\n};\n\ntemplate<typename T>\nconstexpr T negative_infinity() {\n    return\
    \ infinity_traits<T>::template value<false>();\n}\n\ntemplate<typename T>\nconstexpr\
    \ T positive_infinity() {\n    return infinity_traits<T>::template value<true>();\n\
    }\n#line 4 \"Algebra/Monoid/min_v.hpp\"\n\ntemplate<typename T, auto inf = positive_infinity<T>>\n\
    struct min_v {\n    T val;\n    min_v(T _val = [] {\n        if constexpr (std::is_invocable_v<decltype(inf)>)\
    \ return inf();\n        else return T(inf);\n    }()): val(_val) {}\n    min_v\
    \ operator+(const min_v &rhs) const {\n        return min_v(std::min(val, rhs.val));\n\
    \    }\n    friend std::ostream& operator<<(std::ostream& os, const min_v &v)\
    \ {\n        os << v.val;\n        return os;\n    }\n    friend std::istream&\
    \ operator>>(std::istream& is, min_v &v) {\n        is >> v.val;\n        return\
    \ is;\n    }\n};\n#line 2 \"Algebra/Tag/add_tag.hpp\"\n\ntemplate<typename T>\n\
    struct add_tag {\n    T a;\n    add_tag(T _a = 0): a(_a) {}\n    add_tag& operator+=(const\
    \ add_tag &rhs) {\n        a += rhs.a;\n        return *this;\n    }\n    add_tag\
    \ operator-() const {\n        return add_tag(-a);\n    }\n    friend std::ostream&\
    \ operator<<(std::ostream& os, const add_tag &v) {\n        os << v.a;\n     \
    \   return os;\n    }\n};\n#line 6 \"Algebra/Acted_Monoid/min_v-add.hpp\"\n\n\
    template<typename T, typename U, auto inf = positive_infinity<T>>\nmin_v<T, inf>&\
    \ operator+=(min_v<T, inf> &lhs, const add_tag<U> &rhs) {\n    lhs.val += rhs.a;\n\
    \    return lhs;\n}\n\ntemplate<typename T, typename U, auto inf = positive_infinity<T>>\n\
    min_v<T, inf>& operator-=(min_v<T, inf> &lhs, const add_tag<U> &rhs) requires\
    \ (AssignSubtractable<T, U>) {\n    lhs.val -= rhs.a;\n    return lhs;\n}\n#line\
    \ 6 \"test/1_library_checker/data_structure/range_add_range_min_zkw2.test.cpp\"\
    \n\nint main() {\n    std::ios::sync_with_stdio(0), std::cin.tie(0);\n    int\
    \ n, q;\n    std::cin >> n >> q;\n    std::vector<min_v<long long>> arr(n);\n\
    \    for (auto &v : arr)\n        std::cin >> v;\n    ZkwSegmentTree<min_v<long\
    \ long>, add_tag<long long>, false> seg(arr);\n    while (q--) {\n        int\
    \ type, l, r;\n        std::cin >> type >> l >> r;\n        if (type == 0) {\n\
    \            int x;\n            std::cin >> x;\n            seg.range_transform(l,\
    \ r, add_tag<long long>(x));\n        }\n        else {\n            std::cout\
    \ << seg.range_prod(l, r) << \"\\n\";\n        }\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/range_add_range_min\"\n\
    #include \"assumption.hpp\"\n\n#include \"DataStructure/ZkwSegmentTree.hpp\"\n\
    #include \"Algebra/Acted_Monoid/min_v-add.hpp\"\n\nint main() {\n    std::ios::sync_with_stdio(0),\
    \ std::cin.tie(0);\n    int n, q;\n    std::cin >> n >> q;\n    std::vector<min_v<long\
    \ long>> arr(n);\n    for (auto &v : arr)\n        std::cin >> v;\n    ZkwSegmentTree<min_v<long\
    \ long>, add_tag<long long>, false> seg(arr);\n    while (q--) {\n        int\
    \ type, l, r;\n        std::cin >> type >> l >> r;\n        if (type == 0) {\n\
    \            int x;\n            std::cin >> x;\n            seg.range_transform(l,\
    \ r, add_tag<long long>(x));\n        }\n        else {\n            std::cout\
    \ << seg.range_prod(l, r) << \"\\n\";\n        }\n    }\n}\n"
  dependsOn:
  - assumption.hpp
  - DataStructure/ZkwSegmentTree.hpp
  - Algebra/ValidOperation.hpp
  - Algebra/Acted_Monoid/min_v-add.hpp
  - Algebra/Monoid/min_v.hpp
  - Algebra/infinity.hpp
  - Algebra/Tag/add_tag.hpp
  isVerificationFile: true
  path: test/1_library_checker/data_structure/range_add_range_min_zkw2.test.cpp
  requiredBy: []
  timestamp: '2026-12-17 01:10:42+08:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/1_library_checker/data_structure/range_add_range_min_zkw2.test.cpp
layout: document
redirect_from:
- /verify/test/1_library_checker/data_structure/range_add_range_min_zkw2.test.cpp
- /verify/test/1_library_checker/data_structure/range_add_range_min_zkw2.test.cpp.html
title: test/1_library_checker/data_structure/range_add_range_min_zkw2.test.cpp
---
