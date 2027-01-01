---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Algebra/Monoid/min_v.hpp
    title: Algebra/Monoid/min_v.hpp
  - icon: ':heavy_check_mark:'
    path: Algebra/ValidOperation.hpp
    title: Algebra/ValidOperation.hpp
  - icon: ':heavy_check_mark:'
    path: Algebra/infinity.hpp
    title: Algebra/infinity.hpp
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
    PROBLEM: https://judge.yosupo.jp/problem/staticrmq
    links:
    - https://judge.yosupo.jp/problem/staticrmq
  bundledCode: "#line 1 \"test/1_library_checker/data_structure/static_rmq.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/staticrmq\"\n#line 2 \"assumption.hpp\"\
    \n\n#include <cassert>\n#include <bits/stdc++.h>\n#line 3 \"test/1_library_checker/data_structure/static_rmq.test.cpp\"\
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
    \      std::cerr << \"\\e[0m\\n\";\n    }\n};\n#line 2 \"Algebra/Monoid/min_v.hpp\"\
    \n\n#line 2 \"Algebra/infinity.hpp\"\n\ntemplate<typename T>\nstruct infinity_traits\
    \ {\n    template<bool positive>\n    static constexpr T value() {\n        static_assert(std::numeric_limits<T>::is_specialized);\n\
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
    \ is;\n    }\n};\n#line 6 \"test/1_library_checker/data_structure/static_rmq.test.cpp\"\
    \n\nint main() {\n    std::ios::sync_with_stdio(0), std::cin.tie(0);\n    int\
    \ n, q;\n    std::cin >> n >> q;\n    std::vector<min_v<int>> arr(n);\n    for\
    \ (auto &v : arr)\n        std::cin >> v;\n    SegmentTree<min_v<int>> seg(arr);\n\
    \    while (q--) {\n        int l, r;\n        std::cin >> l >> r;\n        std::cout\
    \ << seg.range_prod(l, r) << \"\\n\";\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/staticrmq\"\n#include \"\
    assumption.hpp\"\n\n#include \"DataStructure/SegmentTree.hpp\"\n#include \"Algebra/Monoid/min_v.hpp\"\
    \n\nint main() {\n    std::ios::sync_with_stdio(0), std::cin.tie(0);\n    int\
    \ n, q;\n    std::cin >> n >> q;\n    std::vector<min_v<int>> arr(n);\n    for\
    \ (auto &v : arr)\n        std::cin >> v;\n    SegmentTree<min_v<int>> seg(arr);\n\
    \    while (q--) {\n        int l, r;\n        std::cin >> l >> r;\n        std::cout\
    \ << seg.range_prod(l, r) << \"\\n\";\n    }\n}\n"
  dependsOn:
  - assumption.hpp
  - DataStructure/SegmentTree.hpp
  - Algebra/ValidOperation.hpp
  - Algebra/Monoid/min_v.hpp
  - Algebra/infinity.hpp
  isVerificationFile: true
  path: test/1_library_checker/data_structure/static_rmq.test.cpp
  requiredBy: []
  timestamp: '2026-12-17 01:10:42+08:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/1_library_checker/data_structure/static_rmq.test.cpp
layout: document
redirect_from:
- /verify/test/1_library_checker/data_structure/static_rmq.test.cpp
- /verify/test/1_library_checker/data_structure/static_rmq.test.cpp.html
title: test/1_library_checker/data_structure/static_rmq.test.cpp
---
