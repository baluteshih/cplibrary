---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Algebra/ValidOperation.hpp
    title: Algebra/ValidOperation.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: Enumerate/distinct_subsequences.hpp
    title: Enumerate/distinct_subsequences.hpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/1_library_checker/data_structure/point_add_range_sum.test.cpp
    title: test/1_library_checker/data_structure/point_add_range_sum.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/1_library_checker/data_structure/point_set_range_composite.test.cpp
    title: test/1_library_checker/data_structure/point_set_range_composite.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/1_library_checker/data_structure/predecessor_problem.test.cpp
    title: test/1_library_checker/data_structure/predecessor_problem.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/1_library_checker/data_structure/range_add_range_min.test.cpp
    title: test/1_library_checker/data_structure/range_add_range_min.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/1_library_checker/data_structure/range_affine_point_get.test.cpp
    title: test/1_library_checker/data_structure/range_affine_point_get.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/1_library_checker/data_structure/range_affine_range_sum.test.cpp
    title: test/1_library_checker/data_structure/range_affine_range_sum.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/1_library_checker/data_structure/range_chmin_chmax_add_range_sum.test.cpp
    title: test/1_library_checker/data_structure/range_chmin_chmax_add_range_sum.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/1_library_checker/data_structure/static_rmq.test.cpp
    title: test/1_library_checker/data_structure/static_rmq.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/1_library_checker/tree/vertex_set_path_composite.test.cpp
    title: test/1_library_checker/tree/vertex_set_path_composite.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"DataStructure/SegmentTree.hpp\"\n\n#line 2 \"Algebra/ValidOperation.hpp\"\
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
    \      std::cerr << \"\\e[0m\\n\";\n    }\n};\n"
  code: "#pragma once\n\n#include \"Algebra/ValidOperation.hpp\"\n\ntemplate<typename\
    \ Value = int, typename Tag = void, bool pushdown = true>\nclass SegmentTree {\n\
    \    static constexpr bool hasTag = !std::is_same_v<Tag, void>;\n    static_assert(pushdown\
    \ || hasTag, \"Lazy tag must exist when pushdown is false\");\n    static_assert(!hasTag\
    \ || (AssignAddable<Value, Tag> && AssignAddable<Tag, Tag>));\n    int n;\n  \
    \  std::vector<Value> seg;\n    struct Empty {};\n    [[no_unique_address]] std::conditional_t<hasTag,\
    \ std::vector<Tag>, Empty> lazy;\n    using TagParam = std::conditional_t<hasTag,\
    \ Tag, Empty>;\n    Value get_val(int rt) {\n        if constexpr (pushdown) return\
    \ seg[rt];\n        else {\n            Value res = seg[rt];\n            res\
    \ += lazy[rt];\n            return res;\n        }\n    }\n    void up(int rt)\
    \ {\n        seg[rt] = get_val(rt << 1) + get_val(rt << 1 | 1);\n    }\n    void\
    \ give_tag(int rt, const TagParam &tag) requires (hasTag) {\n        if constexpr\
    \ (pushdown) seg[rt] += tag;\n        lazy[rt] += tag;\n    }\n    void down(int\
    \ rt) requires (hasTag && pushdown) {\n        give_tag(rt << 1, lazy[rt]);\n\
    \        give_tag(rt << 1 | 1, lazy[rt]);\n        lazy[rt] = Tag();\n    }\n\
    \    void initialize(int l, int r, int rt, const auto &gen) {\n        if (r -\
    \ l == 1) \n            return seg[rt] = gen(l), void();\n        int mid = (l\
    \ + r) >> 1;\n        initialize(l, mid, rt << 1, gen);\n        initialize(mid,\
    \ r, rt << 1 | 1, gen);\n        up(rt);\n    }\n    Value range_prod(int L, int\
    \ R, int l, int r, int rt) {\n        if (L <= l && R >= r)\n            return\
    \ get_val(rt);\n        if constexpr (hasTag && pushdown) down(rt);\n        int\
    \ mid = (l + r) >> 1;\n        if constexpr (pushdown) {\n            if (R <=\
    \ mid) return range_prod(L, R, l, mid, rt << 1);\n            if (L >= mid) return\
    \ range_prod(L, R, mid, r, rt << 1 | 1);\n            return range_prod(L, R,\
    \ l, mid, rt << 1) + range_prod(L, R, mid, r, rt << 1 | 1); \n        }\n    \
    \    else {\n            Value res = R <= mid ? range_prod(L, R, l, mid, rt <<\
    \ 1) :\n                        L >= mid ? range_prod(L, R, mid, r, rt << 1 |\
    \ 1) :\n                        range_prod(L, R, l, mid, rt << 1) + range_prod(L,\
    \ R, mid, r, rt << 1 | 1);\n            res += lazy[rt];\n            return res;\n\
    \        }\n    }\n    void modify(int x, int l, int r, int rt, const Value &v)\
    \ {\n        if (r - l == 1)\n            return seg[rt] = v, void();\n      \
    \  if constexpr (hasTag && pushdown) down(rt);\n        int mid = (l + r) >> 1;\n\
    \        if constexpr (pushdown) {\n            if (x < mid) modify(x, l, mid,\
    \ rt << 1, v);\n            else modify(x, mid, r, rt << 1 | 1, v);\n        }\n\
    \        else {\n            static_assert(AssignSubtractable<Value, Tag>);\n\
    \            Value nv = v;\n            nv -= lazy[rt];\n            if (x < mid)\
    \ modify(x, l, mid, rt << 1, nv);\n            else modify(x, mid, r, rt << 1\
    \ | 1, nv);\n        }\n        up(rt);\n    }\n    void transform(int x, int\
    \ l, int r, int rt, const auto &func) {\n        if (r - l == 1)\n           \
    \ return func(seg[rt]), void();\n        if constexpr (hasTag && pushdown) down(rt);\n\
    \        int mid = (l + r) >> 1;\n        if (x < mid) transform(x, l, mid, rt\
    \ << 1, func);\n        else transform(x, mid, r, rt << 1 | 1, func);\n      \
    \  up(rt);\n    }\n    void range_transform(int L, int R, int l, int r, int rt,\
    \ const TagParam &tag) requires (hasTag) {\n        if (L <= l && R >= r)\n  \
    \          return give_tag(rt, tag);\n        if constexpr (pushdown) down(rt);\n\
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
    \      std::cerr << \"\\e[0m\\n\";\n    }\n};\n"
  dependsOn:
  - Algebra/ValidOperation.hpp
  isVerificationFile: false
  path: DataStructure/SegmentTree.hpp
  requiredBy:
  - Enumerate/distinct_subsequences.hpp
  timestamp: '2026-11-02 10:56:38+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/1_library_checker/tree/vertex_set_path_composite.test.cpp
  - test/1_library_checker/data_structure/range_affine_range_sum.test.cpp
  - test/1_library_checker/data_structure/range_chmin_chmax_add_range_sum.test.cpp
  - test/1_library_checker/data_structure/static_rmq.test.cpp
  - test/1_library_checker/data_structure/range_affine_point_get.test.cpp
  - test/1_library_checker/data_structure/predecessor_problem.test.cpp
  - test/1_library_checker/data_structure/point_set_range_composite.test.cpp
  - test/1_library_checker/data_structure/point_add_range_sum.test.cpp
  - test/1_library_checker/data_structure/range_add_range_min.test.cpp
documentation_of: DataStructure/SegmentTree.hpp
layout: document
title: Segment Tree
---

A versatile, $0$-based Segment Tree supporting point/range updates and various queries including binary search and Segment Tree Beats.

## Template Parameters

```cpp
template<typename Value = int, typename Tag = void, bool pushdown = true>
class SegmentTree;
```

* `Value`: The type of elements.
    * Must support associative property `operator+` for merging two `Value` objects (commutative or non-commutative depending on usage).
    * Must have a default constructor `Value()` acting as the identity element.
* `Tag`: The type of lazy tags. Use `void` if no lazy propagation is needed.
    * Must support `operator+=` for tag composition (`Tag += Tag`) and applying to a value (`Value += Tag`).
    * Must have a default constructor `Tag()` acting as the identity tag.
* `pushdown`: If `true`, uses standard lazy propagation. If `false`, uses tag permanentization (requires commutative operations in some cases).

---

## Constructor (Size)

```cpp
SegmentTree(int size);
```

* `size` is the number of elements.
* $O(N)$ time

Constructs a Segment Tree of given size, initialized with `Value()`.

---

## Constructor (Array)

```cpp
SegmentTree(const vector<Value> &data);
```

* $O(N)$ time

Constructs a Segment Tree from an existing array.

---

## get

```cpp
Value get(int x);
```

* `x` is $0$-indexed.
* $O(\log N)$ time

Returns the value at index `x`.

---

## range_prod

```cpp
Value range_prod(int l, int r);
```

* `l` and `r` are $0$-indexed, representing the half-open interval `[l, r)`.
* $O(\log N)$ time

Returns the product (sum) of the range `[l, r)`. Returns `Value()` if `l == r`.

---

## modify

```cpp
void modify(int x, const Value &v);
```

* `x` is $0$-indexed.
* $O(\log N)$ time

Sets the value at index `x` to `v`.

---

## transform

```cpp
void transform(int x, const auto &func);
```

* `x` is $0$-indexed.
* `func` is a callable (e.g., lambda) that takes a `Value&`.
* $O(\log N)$ time

Applies `func(Value &node)` to the leaf node at index `x`.

---

## range_transform

```cpp
void range_transform(int l, int r, const Tag &tag);
```

* Requires `Tag` not to be `void`.
* $O(\log N)$ time

Applies the lazy tag `tag` to the range `[l, r)`.

---

## range_transform_beats

```cpp
void range_transform_beats(int l, int r, const auto &tag, const auto &tag_condition);
```

* Requires `Tag` not to be `void`.
* `tag_condition`
    * A callable (e.g., lambda) that takes a `Value&`
    * Return value: a `bool` value. `true` if the tag can be directly applied to a node's subtree.
* Amortized $O(\log^2 N)$ or $O(\log N)$ depending on different scenario.

Performs a "Segment Tree Beats" update on the range `[l, r)`.

---

## range_left_search

```cpp
int range_left_search(const auto &condition, int l = -1, int r = -1);
```

* $O(\log N)$ time
* `condition`
    * A callable (e.g., lambda) that takes a `Value&`.
    * Return value: a `bool` value. `true` if the target is located within the node's subtree.

Perform segment tree binary search within the range $[l, r)$ with left half first.
* Return the found index; if not found, returns `r`.
* If `l` and `r` are not provided, searches the entire tree.

---

## range_right_search

```cpp
int range_right_search(const auto &condition, int l = -1, int r = -1);
```

* $O(\log N)$ time
* `condition`
    * A callable (e.g., lambda) that takes a `Value&`.
    * Return value: a `bool` value. `true` if the target is located within the node's subtree.

Perform segment tree binary search within the range $(l, r]$ with right half first.
* Return the found index; if not found, returns `l`.
* If `l` and `r` are not provided, searches the entire tree.

---

## Debugging Methods

### printinfo
```cpp
void printinfo(int l, int r);
```
Prints detailed information (values and tags) for nodes covering the range `[l, r)`.

### printall
```cpp
void printall();
```
Prints information for all nodes in the Segment Tree.
