---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Algebra/ValidOperation.hpp
    title: Algebra/ValidOperation.hpp
  - icon: ':heavy_check_mark:'
    path: DataStructure/SegmentTree.hpp
    title: Segment Tree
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
    PROBLEM: https://judge.yosupo.jp/problem/range_chmin_chmax_add_range_sum
    links:
    - https://judge.yosupo.jp/problem/range_chmin_chmax_add_range_sum
  bundledCode: "#line 1 \"test/1_library_checker/data_structure/range_chmin_chmax_add_range_sum.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/range_chmin_chmax_add_range_sum\"\
    \n#line 2 \"assumption.hpp\"\n\n#include <cassert>\n#include <bits/stdc++.h>\n\
    #line 3 \"test/1_library_checker/data_structure/range_chmin_chmax_add_range_sum.test.cpp\"\
    \n\n#line 2 \"DataStructure/SegmentTree.hpp\"\n\n#line 2 \"Algebra/ValidOperation.hpp\"\
    \n\ntemplate <typename A, typename B>\nconcept Addable = !std::is_void_v<A> &&\
    \ !std::is_void_v<B> && requires(A a, B b) { a + b; };\n\ntemplate <typename A,\
    \ typename B>\nconcept Subtractable = !std::is_void_v<A> && !std::is_void_v<B>\
    \ && requires(A a, B b) { a - b; };\n\ntemplate <typename A, typename B>\nconcept\
    \ Multiplicable = !std::is_void_v<A> && !std::is_void_v<B> && requires(A a, B\
    \ b) { a * b; };\n\ntemplate <typename A, typename B>\nconcept AssignAddable =\
    \ !std::is_void_v<A> && !std::is_void_v<B> && requires(A a, B b) { a += b; };\n\
    \ntemplate <typename A, typename B>\nconcept AssignSubtractable = !std::is_void_v<A>\
    \ && !std::is_void_v<B> && requires(A a, B b) { a -= b; };\n#line 4 \"DataStructure/SegmentTree.hpp\"\
    \n\ntemplate<typename Value = int, typename Tag = void, bool pushdown = true>\n\
    class SegmentTree {\n    static constexpr bool hasTag = !std::is_same_v<Tag, void>;\n\
    \    static_assert(pushdown || hasTag, \"Lazy tag must exist when pushdown is\
    \ false\");\n    static_assert(!hasTag || (AssignAddable<Value, Tag> && AssignAddable<Tag,\
    \ Tag>));\n    int n;\n    std::vector<Value> seg;\n    struct Empty {};\n   \
    \ [[no_unique_address]] std::conditional_t<hasTag, std::vector<Tag>, Empty> lazy;\n\
    \    using TagParam = std::conditional_t<hasTag, Tag, Empty>;\n    Value get_val(int\
    \ rt) {\n        if constexpr (pushdown) return seg[rt];\n        else {\n   \
    \         Value res = seg[rt];\n            res += lazy[rt];\n            return\
    \ res;\n        }\n    }\n    void up(int rt) {\n        seg[rt] = get_val(rt\
    \ << 1) + get_val(rt << 1 | 1);\n    }\n    void give_tag(int rt, const TagParam\
    \ &tag) requires (hasTag) {\n        if constexpr (pushdown) seg[rt] += tag;\n\
    \        lazy[rt] += tag;\n    }\n    void down(int rt) requires (hasTag && pushdown)\
    \ {\n        give_tag(rt << 1, lazy[rt]);\n        give_tag(rt << 1 | 1, lazy[rt]);\n\
    \        lazy[rt] = Tag();\n    }\n    void initialize(int l, int r, int rt, const\
    \ auto &gen) {\n        if (r - l == 1) \n            return seg[rt] = gen(l),\
    \ void();\n        int mid = (l + r) >> 1;\n        initialize(l, mid, rt << 1,\
    \ gen);\n        initialize(mid, r, rt << 1 | 1, gen);\n        up(rt);\n    }\n\
    \    Value range_prod(int L, int R, int l, int r, int rt) {\n        if (L <=\
    \ l && R >= r)\n            return get_val(rt);\n        if constexpr (hasTag\
    \ && pushdown) down(rt);\n        int mid = (l + r) >> 1;\n        if constexpr\
    \ (pushdown) {\n            if (R <= mid) return range_prod(L, R, l, mid, rt <<\
    \ 1);\n            if (L >= mid) return range_prod(L, R, mid, r, rt << 1 | 1);\n\
    \            return range_prod(L, R, l, mid, rt << 1) + range_prod(L, R, mid,\
    \ r, rt << 1 | 1); \n        }\n        else {\n            Value res = R <= mid\
    \ ? range_prod(L, R, l, mid, rt << 1) :\n                        L >= mid ? range_prod(L,\
    \ R, mid, r, rt << 1 | 1) :\n                        range_prod(L, R, l, mid,\
    \ rt << 1) + range_prod(L, R, mid, r, rt << 1 | 1);\n            res += lazy[rt];\n\
    \            return res;\n        }\n    }\n    void modify(int x, int l, int\
    \ r, int rt, const Value &v) {\n        if (r - l == 1)\n            return seg[rt]\
    \ = v, void();\n        if constexpr (hasTag && pushdown) down(rt);\n        int\
    \ mid = (l + r) >> 1;\n        if constexpr (pushdown) {\n            if (x <\
    \ mid) modify(x, l, mid, rt << 1, v);\n            else modify(x, mid, r, rt <<\
    \ 1 | 1, v);\n        }\n        else {\n            static_assert(AssignSubtractable<Value,\
    \ Tag>);\n            Value nv = v;\n            nv -= lazy[rt];\n           \
    \ if (x < mid) modify(x, l, mid, rt << 1, nv);\n            else modify(x, mid,\
    \ r, rt << 1 | 1, nv);\n        }\n        up(rt);\n    }\n    void transform(int\
    \ x, int l, int r, int rt, const auto &func) {\n        if (r - l == 1)\n    \
    \        return func(seg[rt]), void();\n        if constexpr (hasTag && pushdown)\
    \ down(rt);\n        int mid = (l + r) >> 1;\n        if (x < mid) transform(x,\
    \ l, mid, rt << 1, func);\n        else transform(x, mid, r, rt << 1 | 1, func);\n\
    \        up(rt);\n    }\n    void range_transform(int L, int R, int l, int r,\
    \ int rt, const TagParam &tag) requires (hasTag) {\n        if (L <= l && R >=\
    \ r)\n            return give_tag(rt, tag);\n        if constexpr (pushdown) down(rt);\n\
    \        int mid = (l + r) >> 1;\n        if (L < mid) range_transform(L, R, l,\
    \ mid, rt << 1, tag);\n        if (R > mid) range_transform(L, R, mid, r, rt <<\
    \ 1 | 1, tag);\n        up(rt);\n    }\n    void range_transform_beats(int L,\
    \ int R, int l, int r, int rt, const TagParam &tag, const auto &tag_condition,\
    \ auto... tag_sum) requires (hasTag) {\n        if (L <= l && R >= r && tag_condition([&]{\n\
    \            if constexpr (pushdown) return seg[rt];\n            else {\n   \
    \             Value res = get_val(rt);\n                ((res += tag_sum), ...);\n\
    \                return res;\n            }\n        }()))\n            return\
    \ give_tag(rt, tag);\n        assert(r - l > 1);\n        if constexpr (pushdown)\
    \ down(rt);\n        else ((tag_sum += lazy[rt]), ...);\n        int mid = (l\
    \ + r) >> 1;\n        if (L < mid) range_transform_beats(L, R, l, mid, rt << 1,\
    \ tag, tag_condition, tag_sum...);\n        if (R > mid) range_transform_beats(L,\
    \ R, mid, r, rt << 1 | 1, tag, tag_condition, tag_sum...);\n        up(rt);\n\
    \    }\n    int range_left_search(int L, int R, int l, int r, int rt, const auto\
    \ &condition, auto... tag_sum) {\n        if (r - l == 1) {\n            if (!condition([&]{\n\
    \                if constexpr (pushdown) return seg[rt];\n                else\
    \ {\n                    Value res = get_val(rt);\n                    ((res +=\
    \ tag_sum), ...);\n                    return res;\n                }\n      \
    \      }()))\n                return R;\n            return l;\n        }\n  \
    \      int mid = (l + r) >> 1;\n        if constexpr (hasTag && pushdown) down(rt);\n\
    \        if constexpr (!pushdown) ((tag_sum += lazy[rt]), ...);\n        if (L\
    \ <= l && R >= r) {\n            if (condition([&]{\n                if constexpr\
    \ (pushdown) return seg[rt << 1];\n                else {\n                  \
    \  Value res = get_val(rt << 1);\n                    ((res += tag_sum), ...);\n\
    \                    return res;\n                }\n            }()))\n     \
    \           return range_left_search(L, R, l, mid, rt << 1, condition, tag_sum...);\n\
    \            return range_left_search(L, R, mid, r, rt << 1 | 1, condition, tag_sum...);\n\
    \        }\n        int left = R;\n        if (L < mid) left = range_left_search(L,\
    \ R, l, mid, rt << 1, condition, tag_sum...);\n        if (left == R) {\n    \
    \        if (R > mid) return range_left_search(L, R, mid, r, rt << 1 | 1, condition,\
    \ tag_sum...);\n            return R;\n        }\n        return left;\n    }\n\
    \    int range_right_search(int L, int R, int l, int r, int rt, const auto &condition,\
    \ auto... tag_sum) {\n        if (r - l == 1) {\n            if (!condition([&]{\n\
    \                if constexpr (pushdown) return seg[rt];\n                else\
    \ {\n                    Value res = get_val(rt);\n                    ((res +=\
    \ tag_sum), ...);\n                    return res;\n                }\n      \
    \      }()))\n                return L - 1;\n            return l;\n        }\n\
    \        int mid = (l + r) >> 1;\n        if constexpr (hasTag && pushdown) down(rt);\n\
    \        if constexpr (!pushdown) ((tag_sum += lazy[rt]), ...);\n        if (L\
    \ <= l && R >= r) {\n            if (condition([&]{\n                if constexpr\
    \ (pushdown) return seg[rt << 1 | 1];\n                else {\n              \
    \      Value res = get_val(rt << 1 | 1);\n                    ((res += tag_sum),\
    \ ...);\n                    return res;\n                }\n            }()))\n\
    \                return range_right_search(L, R, mid, r, rt << 1 | 1, condition,\
    \ tag_sum...);\n            return range_right_search(L, R, l, mid, rt << 1, condition,\
    \ tag_sum...);\n        }\n        int right = L - 1;\n        if (R > mid) right\
    \ = range_right_search(L, R, mid, r, rt << 1 | 1, condition, tag_sum...);\n  \
    \      if (right == L - 1) {\n            if (L < mid) return range_right_search(L,\
    \ R, l, mid, rt << 1, condition, tag_sum...);\n            return L - 1;\n   \
    \     }\n        return right;\n    }\n    Value get(int x, int l, int r, int\
    \ rt) {\n        [[no_unique_address]] std::conditional_t<!pushdown, Tag, Empty>\
    \ tag;\n        while (r - l > 1) {\n            if constexpr (hasTag && pushdown)\
    \ down(rt);\n            if constexpr (!pushdown) tag += lazy[rt];\n         \
    \   int mid = (l + r) >> 1;\n            if (x < mid) r = mid, rt = rt << 1;\n\
    \            else l = mid, rt = rt << 1 | 1;\n        }\n        if constexpr\
    \ (pushdown) return seg[rt];\n        else {\n            Value res = get_val(rt);\n\
    \            res += tag;\n            return res;\n        }\n    }\n    void\
    \ printnode(int l, int r, int rt) {\n        std::cerr << \"[\" << l << \", \"\
    \ << r << \"): \";\n        if constexpr (hasTag) std::cerr << \"val = \" << seg[rt]\
    \ << \", tag = \" << lazy[rt];\n        else std::cerr << seg[rt];\n        std::cerr\
    \ << \"\\n\";\n    }\n    void printinfo(int L, int R, int l, int r, int rt) {\n\
    \        printnode(l, r, rt);\n        if (L <= l && R >= r)\n            return;\n\
    \        int mid = (l + r) >> 1;\n        if (L < mid) printinfo(L, R, l, mid,\
    \ rt << 1);\n        if (R > mid) printinfo(L, R, mid, r, rt << 1 | 1);\n    }\n\
    \    void printall(int l, int r, int rt) {\n        printnode(l, r, rt);\n   \
    \     if (r - l == 1) return;\n        int mid = (l + r) >> 1;\n        printall(l,\
    \ mid, rt << 1);\n        printall(mid, r, rt << 1 | 1);\n    }\npublic:\n   \
    \ template <typename Gen>\n    SegmentTree(int size, Gen gen) : n(size), seg(size\
    \ << 2) { \n        if constexpr (hasTag) lazy.resize(size << 2); \n        initialize(0,\
    \ size, 1, gen);\n    }\n    SegmentTree(const std::vector<Value> &data) : SegmentTree(data.size(),\
    \ [&](int i) { return data[i]; }) {}\n    SegmentTree(int size, const Value &v)\
    \ : SegmentTree(size, [&v](int) { return v; }) {}\n    SegmentTree(int size) :\
    \ SegmentTree(size, [](int) { return Value(); }) {}\n    Value get(int x) {\n\
    \        assert(0 <= x && x < n);\n        return get(x, 0, n, 1);\n    }\n  \
    \  Value range_prod(int l, int r) {\n        assert(0 <= l && r <= n);\n     \
    \   assert(l <= r);\n        if (l == r) return Value();\n        return range_prod(l,\
    \ r, 0, n, 1);\n    }\n    void modify(int x, const Value &v) {\n        assert(0\
    \ <= x && x < n);\n        modify(x, 0, n, 1, v);\n    }\n    void transform(int\
    \ x, const auto &func) {\n        assert(0 <= x && x < n);\n        transform(x,\
    \ 0, n, 1, func);\n    }\n    void range_transform(int l, int r, const TagParam\
    \ &tag) requires (hasTag) {\n        assert(0 <= l && r <= n);\n        assert(l\
    \ <= r);\n        if (l < r)\n            range_transform(l, r, 0, n, 1, tag);\n\
    \    }\n    void range_transform_beats(int l, int r, const TagParam &tag, const\
    \ auto &tag_condition) requires (hasTag) {\n        assert(0 <= l && r <= n);\n\
    \        assert(l <= r);\n        if (l < r)\n            range_transform_beats(l,\
    \ r, 0, n, 1, tag, tag_condition);\n    }\n    int range_left_search(const auto\
    \ &condition, int l = -1, int r = -1) {\n        if (l == -1 && r == -1) l = 0,\
    \ r = n;\n        assert(0 <= l && r <= n);\n        assert(l <= r);\n       \
    \ if (l == r) return r;\n        return range_left_search(l, r, 0, n, 1, condition);\n\
    \    }\n    int range_right_search(const auto &condition, int l = -1, int r =\
    \ -1) {\n        if (l == -1 && r == -1) l = -1, r = n - 1;\n        ++l, ++r;\n\
    \        assert(0 <= l && r <= n);\n        assert(l <= r);\n        if (l ==\
    \ r) return l - 1;\n        return range_right_search(l, r, 0, n, 1, condition);\n\
    \    }\n    void printinfo(int l, int r) {\n        assert(0 <= l && r <= n);\n\
    \        assert(l <= r);\n        std::cerr << \"\\e[1;33mInfo [\" << l << \"\
    , \" << r << \"):\\n\";\n        if (l < r) \n            printinfo(l, r, 0, n,\
    \ 1);\n        std::cerr << \"\\e[0m\\n\";\n    }\n    void printall() {\n   \
    \     std::cerr << \"\\e[1;33mInfo all:\\n\";\n        printall(0, n, 1);\n  \
    \      std::cerr << \"\\e[0m\\n\";\n    }\n};\n#line 5 \"test/1_library_checker/data_structure/range_chmin_chmax_add_range_sum.test.cpp\"\
    \n\nconst long long INF = 1e18;\n\nstruct Tag {\n    long long lazymax, lazymin,\
    \ lazyadd;\n    Tag(long long _mx = -INF, long long _mn = INF, long long _add\
    \ = 0): lazymax(_mx), lazymin(_mn), lazyadd(_add) {}\n    Tag& operator+=(const\
    \ Tag &rhs) {\n        lazyadd += rhs.lazyadd;\n        if (lazymax != -INF) lazymax\
    \ += rhs.lazyadd;\n        if (lazymin != INF) lazymin += rhs.lazyadd;\n     \
    \   if (rhs.lazymin != INF) { \n            lazymin = std::min(lazymin, rhs.lazymin);\n\
    \            lazymax = std::min(lazymax, rhs.lazymin);\n        }\n        if\
    \ (rhs.lazymax != -INF) lazymax = std::max(lazymax, rhs.lazymax);\n        return\
    \ *this;\n    }\n};\n\nstruct Value {\n    long long sum;\n    long long mx, mxcnt,\
    \ smx;\n    long long mi, micnt, smi;\n    int sz;\n    Value(long long _v = 0,\
    \ int _sz = 0): sum(_v), mx(_v), mxcnt(1), smx(-INF), mi(_v), micnt(1), smi(INF),\
    \ sz(_sz) {}\n    Value operator+(const Value &rhs) const {\n        Value res;\n\
    \        res.sum = sum + rhs.sum;\n        res.mx = std::max(mx, rhs.mx);\n  \
    \      res.mi = std::min(mi, rhs.mi);\n        if (mx == rhs.mx) {\n         \
    \   res.mxcnt = mxcnt + rhs.mxcnt;\n            res.smx = std::max(smx, rhs.smx);\n\
    \        }\n        else if (mx > rhs.mx) {\n            res.mxcnt = mxcnt;\n\
    \            res.smx = std::max(smx, rhs.mx);\n        }\n        else {\n   \
    \         res.mxcnt = rhs.mxcnt;\n            res.smx = std::max(mx, rhs.smx);\n\
    \        }\n        if (mi == rhs.mi) {\n            res.micnt = micnt + rhs.micnt;\n\
    \            res.smi = std::min(smi, rhs.smi);\n        }\n        else if (mi\
    \ < rhs.mi) {\n            res.micnt = micnt;\n            res.smi = std::min(smi,\
    \ rhs.mi);\n        }\n        else {\n            res.micnt = rhs.micnt;\n  \
    \          res.smi = std::min(mi, rhs.smi);\n        }\n        res.sz = sz +\
    \ rhs.sz;\n        return res;\n    }\n    Value& operator+=(const Tag &tag) {\n\
    \        mx += tag.lazyadd;\n        if (smx != -INF) smx += tag.lazyadd;\n  \
    \      mi += tag.lazyadd;\n        if (smi != INF) smi += tag.lazyadd;\n     \
    \   sum += tag.lazyadd * sz;\n        if (tag.lazymin < mx) {\n            assert(tag.lazymin\
    \ > smx);\n            sum += mxcnt * (tag.lazymin - mx);\n            if (mx\
    \ == smi) smi = tag.lazymin;\n            if (mx == mi) mi = tag.lazymin;\n  \
    \          mx = tag.lazymin;\n        }\n        if (tag.lazymax > mi) {   \n\
    \            assert(tag.lazymax < smi);\n            sum += micnt * (tag.lazymax\
    \ - mi);\n            if (mi == smx) smx = tag.lazymax;\n            if (mi ==\
    \ mx) mx = tag.lazymax;\n            mi = tag.lazymax;\n        }\n        return\
    \ *this;\n    }\n    friend std::ostream& operator<<(std::ostream& os, const Value\
    \ &v) {\n        os << v.sum;\n        return os;\n    }\n};\n\nint main() {\n\
    \    std::ios::sync_with_stdio(0), std::cin.tie(0);\n    int n, m;\n    std::cin\
    \ >> n >> m;\n    std::vector<Value> val(n);\n    for (int i = 0; i < n; ++i)\
    \ {\n        long long x;\n        std::cin >> x;\n        val[i] = Value(x, 1);\n\
    \    }\n    SegmentTree<Value, Tag> seg(val);\n    while (m--) {\n        int\
    \ k, x, y;\n        long long t;\n        std::cin >> k >> x >> y;\n        if\
    \ (k == 0)\n            std::cin >> t, seg.range_transform_beats(x, y, Tag(-INF,\
    \ t, 0), [&](const Value &v) {\n                return t > v.smx; \n         \
    \   });\n        else if (k == 1)\n            std::cin >> t, seg.range_transform_beats(x,\
    \ y, Tag(t, INF, 0), [&](const Value &v) {\n                return t < v.smi;\n\
    \            });\n        else if (k == 2)\n            std::cin >> t, seg.range_transform(x,\
    \ y, Tag(-INF, INF, t));\n        else\n            std::cout << seg.range_prod(x,\
    \ y) << \"\\n\";\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/range_chmin_chmax_add_range_sum\"\
    \n#include \"assumption.hpp\"\n\n#include \"DataStructure/SegmentTree.hpp\"\n\n\
    const long long INF = 1e18;\n\nstruct Tag {\n    long long lazymax, lazymin, lazyadd;\n\
    \    Tag(long long _mx = -INF, long long _mn = INF, long long _add = 0): lazymax(_mx),\
    \ lazymin(_mn), lazyadd(_add) {}\n    Tag& operator+=(const Tag &rhs) {\n    \
    \    lazyadd += rhs.lazyadd;\n        if (lazymax != -INF) lazymax += rhs.lazyadd;\n\
    \        if (lazymin != INF) lazymin += rhs.lazyadd;\n        if (rhs.lazymin\
    \ != INF) { \n            lazymin = std::min(lazymin, rhs.lazymin);\n        \
    \    lazymax = std::min(lazymax, rhs.lazymin);\n        }\n        if (rhs.lazymax\
    \ != -INF) lazymax = std::max(lazymax, rhs.lazymax);\n        return *this;\n\
    \    }\n};\n\nstruct Value {\n    long long sum;\n    long long mx, mxcnt, smx;\n\
    \    long long mi, micnt, smi;\n    int sz;\n    Value(long long _v = 0, int _sz\
    \ = 0): sum(_v), mx(_v), mxcnt(1), smx(-INF), mi(_v), micnt(1), smi(INF), sz(_sz)\
    \ {}\n    Value operator+(const Value &rhs) const {\n        Value res;\n    \
    \    res.sum = sum + rhs.sum;\n        res.mx = std::max(mx, rhs.mx);\n      \
    \  res.mi = std::min(mi, rhs.mi);\n        if (mx == rhs.mx) {\n            res.mxcnt\
    \ = mxcnt + rhs.mxcnt;\n            res.smx = std::max(smx, rhs.smx);\n      \
    \  }\n        else if (mx > rhs.mx) {\n            res.mxcnt = mxcnt;\n      \
    \      res.smx = std::max(smx, rhs.mx);\n        }\n        else {\n         \
    \   res.mxcnt = rhs.mxcnt;\n            res.smx = std::max(mx, rhs.smx);\n   \
    \     }\n        if (mi == rhs.mi) {\n            res.micnt = micnt + rhs.micnt;\n\
    \            res.smi = std::min(smi, rhs.smi);\n        }\n        else if (mi\
    \ < rhs.mi) {\n            res.micnt = micnt;\n            res.smi = std::min(smi,\
    \ rhs.mi);\n        }\n        else {\n            res.micnt = rhs.micnt;\n  \
    \          res.smi = std::min(mi, rhs.smi);\n        }\n        res.sz = sz +\
    \ rhs.sz;\n        return res;\n    }\n    Value& operator+=(const Tag &tag) {\n\
    \        mx += tag.lazyadd;\n        if (smx != -INF) smx += tag.lazyadd;\n  \
    \      mi += tag.lazyadd;\n        if (smi != INF) smi += tag.lazyadd;\n     \
    \   sum += tag.lazyadd * sz;\n        if (tag.lazymin < mx) {\n            assert(tag.lazymin\
    \ > smx);\n            sum += mxcnt * (tag.lazymin - mx);\n            if (mx\
    \ == smi) smi = tag.lazymin;\n            if (mx == mi) mi = tag.lazymin;\n  \
    \          mx = tag.lazymin;\n        }\n        if (tag.lazymax > mi) {   \n\
    \            assert(tag.lazymax < smi);\n            sum += micnt * (tag.lazymax\
    \ - mi);\n            if (mi == smx) smx = tag.lazymax;\n            if (mi ==\
    \ mx) mx = tag.lazymax;\n            mi = tag.lazymax;\n        }\n        return\
    \ *this;\n    }\n    friend std::ostream& operator<<(std::ostream& os, const Value\
    \ &v) {\n        os << v.sum;\n        return os;\n    }\n};\n\nint main() {\n\
    \    std::ios::sync_with_stdio(0), std::cin.tie(0);\n    int n, m;\n    std::cin\
    \ >> n >> m;\n    std::vector<Value> val(n);\n    for (int i = 0; i < n; ++i)\
    \ {\n        long long x;\n        std::cin >> x;\n        val[i] = Value(x, 1);\n\
    \    }\n    SegmentTree<Value, Tag> seg(val);\n    while (m--) {\n        int\
    \ k, x, y;\n        long long t;\n        std::cin >> k >> x >> y;\n        if\
    \ (k == 0)\n            std::cin >> t, seg.range_transform_beats(x, y, Tag(-INF,\
    \ t, 0), [&](const Value &v) {\n                return t > v.smx; \n         \
    \   });\n        else if (k == 1)\n            std::cin >> t, seg.range_transform_beats(x,\
    \ y, Tag(t, INF, 0), [&](const Value &v) {\n                return t < v.smi;\n\
    \            });\n        else if (k == 2)\n            std::cin >> t, seg.range_transform(x,\
    \ y, Tag(-INF, INF, t));\n        else\n            std::cout << seg.range_prod(x,\
    \ y) << \"\\n\";\n    }\n}\n"
  dependsOn:
  - assumption.hpp
  - DataStructure/SegmentTree.hpp
  - Algebra/ValidOperation.hpp
  isVerificationFile: true
  path: test/1_library_checker/data_structure/range_chmin_chmax_add_range_sum.test.cpp
  requiredBy: []
  timestamp: '2026-11-02 10:56:38+08:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/1_library_checker/data_structure/range_chmin_chmax_add_range_sum.test.cpp
layout: document
redirect_from:
- /verify/test/1_library_checker/data_structure/range_chmin_chmax_add_range_sum.test.cpp
- /verify/test/1_library_checker/data_structure/range_chmin_chmax_add_range_sum.test.cpp.html
title: test/1_library_checker/data_structure/range_chmin_chmax_add_range_sum.test.cpp
---
