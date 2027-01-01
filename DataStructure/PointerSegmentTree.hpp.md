---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Algebra/ValidOperation.hpp
    title: Algebra/ValidOperation.hpp
  - icon: ':heavy_check_mark:'
    path: DataStructure/DefaultAllocator.hpp
    title: Default Allocator
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/1_library_checker/data_structure/persistent_range_affine_range_sum.test.cpp
    title: test/1_library_checker/data_structure/persistent_range_affine_range_sum.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/1_library_checker/data_structure/point_set_range_composite_large_array.test.cpp
    title: test/1_library_checker/data_structure/point_set_range_composite_large_array.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/1_library_checker/data_structure/point_set_range_composite_pointer.test.cpp
    title: test/1_library_checker/data_structure/point_set_range_composite_pointer.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/1_library_checker/data_structure/point_set_range_frequency.test.cpp
    title: test/1_library_checker/data_structure/point_set_range_frequency.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/1_library_checker/data_structure/range_affine_range_sum_large_array.test.cpp
    title: test/1_library_checker/data_structure/range_affine_range_sum_large_array.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/1_library_checker/data_structure/range_affine_range_sum_pointer.test.cpp
    title: test/1_library_checker/data_structure/range_affine_range_sum_pointer.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"DataStructure/PointerSegmentTree.hpp\"\n\n#line 2 \"DataStructure/DefaultAllocator.hpp\"\
    \n\ntemplate<typename T>\nstruct DefaultAllocator {\n    template<typename...\
    \ Args>\n    static T* allocate(Args&&... args) { \n        return new T(std::forward<Args>(args)...);\n\
    \    }\n    static void deallocate(T* p) { delete p; }\n};\n#line 2 \"Algebra/ValidOperation.hpp\"\
    \n\ntemplate <typename A, typename B>\nconcept Addable = !std::is_void_v<A> &&\
    \ !std::is_void_v<B> && requires(A a, B b) { a + b; };\n\ntemplate <typename A,\
    \ typename B>\nconcept Subtractable = !std::is_void_v<A> && !std::is_void_v<B>\
    \ && requires(A a, B b) { a - b; };\n\ntemplate <typename A, typename B>\nconcept\
    \ Multiplicable = !std::is_void_v<A> && !std::is_void_v<B> && requires(A a, B\
    \ b) { a * b; };\n\ntemplate <typename A, typename B>\nconcept AssignAddable =\
    \ !std::is_void_v<A> && !std::is_void_v<B> && requires(A a, B b) { a += b; };\n\
    \ntemplate <typename A, typename B>\nconcept AssignSubtractable = !std::is_void_v<A>\
    \ && !std::is_void_v<B> && requires(A a, B b) { a -= b; };\n#line 5 \"DataStructure/PointerSegmentTree.hpp\"\
    \n\ntemplate<typename Value = int, typename Tag = void, bool pushdown = true,\
    \ template<typename> class Allocator = DefaultAllocator, bool dynamic = false,\
    \ bool persistent = false, typename Index = int>\nclass PointerSegmentTree {\n\
    \    static_assert(std::signed_integral<Index>);\n    static constexpr bool hasTag\
    \ = !std::is_same_v<Tag, void>;\n    static constexpr bool hasGet = requires(Index\
    \ l, Index r) { Value::get(l, r); };\n    static_assert(pushdown || hasTag, \"\
    Lazy tag must exist when pushdown is false\");\n    static_assert(!hasTag || (AssignAddable<Value,\
    \ Tag> && AssignAddable<Tag, Tag>));\n    Index n;\n    struct Empty {};\n   \
    \ template <bool Condition, typename T>\n    static auto get_default() {\n   \
    \     if constexpr (Condition) return T();\n        else return Empty{};\n   \
    \ }\n    struct node {\n        node *l = nullptr, *r = nullptr;\n        Value\
    \ val;\n        [[no_unique_address]] std::conditional_t<hasTag, Tag, Empty> lazy\
    \ = get_default<hasTag, Tag>();\n        Value get_val() {\n            if constexpr\
    \ (pushdown) return val;\n            else {\n                Value res = val;\n\
    \                res += lazy;\n                return res;\n            }\n  \
    \      }\n        void up() {\n            if constexpr (dynamic) {\n        \
    \        val = Value();\n                if (l) val = l->get_val();\n        \
    \        if (r) val = val + r->get_val();\n            }\n            else {\n\
    \                val = l->get_val() + r->get_val();\n            }\n        }\n\
    \        void up(Index lft, Index rgt) requires (dynamic && hasGet) {\n      \
    \      Index mid = std::midpoint(lft, rgt);\n            if (l) val = l->get_val();\n\
    \            else val = Value::get(lft, mid);\n            if (r) val = val +\
    \ r->get_val();\n            else val = val + Value::get(mid, rgt);\n        }\n\
    \        void give_tag(const auto &tag) requires (hasTag) {\n            if constexpr\
    \ (pushdown) val += tag;\n            lazy += tag;\n        }\n        void down(Index\
    \ lbnd, Index rbnd) requires (hasTag && pushdown) {\n            bool need_tag\
    \ = false;\n            if constexpr (hasTag) { \n                if constexpr\
    \ (std::equality_comparable<Tag>) need_tag = (lazy != Tag());\n              \
    \  else need_tag = true;\n            }\n            if (!need_tag) return;\n\
    \            if constexpr (dynamic || persistent) {\n                Index mid\
    \ = std::midpoint(lbnd, rbnd);\n                check_node(l, lbnd, mid);\n  \
    \              check_node(r, mid, rbnd);\n            }\n            l->give_tag(lazy);\n\
    \            r->give_tag(lazy);\n            lazy = Tag();\n        }\n      \
    \  node() = default;\n        node(const auto &v) : val(v) {}\n    };\n    node\
    \ *root = nullptr;\n    using NodeAlloc = Allocator<node>;\n    void initialize(Index\
    \ l, Index r, node *&p, const std::vector<Value> &data) {\n        if (r - l ==\
    \ 1) \n            return p = NodeAlloc::allocate(data[l]), void();\n        p\
    \ = NodeAlloc::allocate();\n        Index mid = std::midpoint(l, r);\n       \
    \ initialize(l, mid, p->l, data);\n        initialize(mid, r, p->r, data);\n \
    \       p->up();\n    }\n    static void check_node(node *&p, Index l, Index r)\
    \ requires (dynamic || persistent) {\n        bool allocated = false; \n     \
    \   if constexpr (dynamic) if (!p) {\n            allocated = true;\n        \
    \    if constexpr (hasGet) p = NodeAlloc::allocate(Value::get(l, r));\n      \
    \      else p = NodeAlloc::allocate();\n        }\n        if constexpr (persistent)\
    \ if (!allocated) p = NodeAlloc::allocate(*p);\n    }\n    Value range_prod(Index\
    \ L, Index R, Index l, Index r, node *p) {\n        if constexpr (dynamic) {\n\
    \            if (!p) {\n                if constexpr (hasGet) return Value::get(std::max(L,\
    \ l), std::min(R, r));\n                return Value();\n            }\n     \
    \   }\n        if (L <= l && R >= r)\n            return p->get_val();\n     \
    \   if constexpr (hasTag && pushdown) p->down(l, r);\n        Index mid = std::midpoint(l,\
    \ r);\n        if constexpr (pushdown) {\n            if (R <= mid) return range_prod(L,\
    \ R, l, mid, p->l);\n            if (L >= mid) return range_prod(L, R, mid, r,\
    \ p->r);\n            return range_prod(L, R, l, mid, p->l) + range_prod(L, R,\
    \ mid, r, p->r); \n        }\n        else {\n            Value res = R <= mid\
    \ ? range_prod(L, R, l, mid, p->l) :\n                        L >= mid ? range_prod(L,\
    \ R, mid, r, p->r) :\n                        range_prod(L, R, l, mid, p->l) +\
    \ range_prod(L, R, mid, r, p->r);\n            res += p->lazy;\n            return\
    \ res;\n        }\n    }\n    void update(node *&p, Index l, Index r) {\n    \
    \    if constexpr (dynamic && hasGet) p->up(l, r);\n        else p->up();\n  \
    \  }\n    void modify(Index x, Index l, Index r, node *&p, const Value &v) {\n\
    \        if constexpr (dynamic || persistent) check_node(p, l, r);\n        if\
    \ (r - l == 1)\n            return p->val = v, void();\n        if constexpr (hasTag\
    \ && pushdown) p->down(l, r);\n        Index mid = std::midpoint(l, r);\n    \
    \    if constexpr (pushdown) {\n            if (x < mid) modify(x, l, mid, p->l,\
    \ v);\n            else modify(x, mid, r, p->r, v);\n        }\n        else {\n\
    \            static_assert(AssignSubtractable<Value, Tag>);\n            Value\
    \ nv = v;\n            nv -= p->lazy;\n            if (x < mid) modify(x, l, mid,\
    \ p->l, nv);\n            else modify(x, mid, r, p->r, nv);\n        }\n     \
    \   update(p, l, r);\n    }\n    void transform(Index x, Index l, Index r, node\
    \ *&p, const auto &func) {\n        if constexpr (dynamic || persistent) check_node(p,\
    \ l, r);\n        if (r - l == 1)\n            return func(p->val), void();\n\
    \        if constexpr (hasTag && pushdown) p->down(l, r);\n        Index mid =\
    \ std::midpoint(l, r);\n        if (x < mid) transform(x, l, mid, p->l, func);\n\
    \        else transform(x, mid, r, p->r, func);\n        update(p, l, r);\n  \
    \  }\n    void range_transform(Index L, Index R, Index l, Index r, node *&p, const\
    \ auto &tag) requires (hasTag) {\n        if constexpr (dynamic || persistent)\
    \ check_node(p, l, r);\n        if (L <= l && R >= r)\n            return p->give_tag(tag);\n\
    \        if constexpr (pushdown) p->down(l, r);\n        Index mid = std::midpoint(l,\
    \ r);\n        if (L < mid) range_transform(L, R, l, mid, p->l, tag);\n      \
    \  if (R > mid) range_transform(L, R, mid, r, p->r, tag);\n        update(p, l,\
    \ r);\n    }\n    void range_transform_beats(Index L, Index R, Index l, Index\
    \ r, node *&p, const auto &tag, const auto &tag_condition, auto... tag_sum) requires\
    \ (hasTag) {\n        if constexpr (dynamic || persistent) check_node(p, l, r);\n\
    \        if (L <= l && R >= r && tag_condition([&]{\n            if constexpr\
    \ (pushdown) return p->val;\n            else {\n                Value res = p->get_val();\n\
    \                ((res += tag_sum), ...);\n                return res;\n     \
    \       }\n        }()))\n            return p->give_tag(tag);\n        assert(r\
    \ - l > 1);\n        if constexpr (pushdown) p->down(l, r);\n        else ((tag_sum\
    \ += p->lazy), ...);\n        Index mid = std::midpoint(l, r);\n        if (L\
    \ < mid) range_transform_beats(L, R, l, mid, p->l, tag, tag_condition, tag_sum...);\n\
    \        if (R > mid) range_transform_beats(L, R, mid, r, p->r, tag, tag_condition,\
    \ tag_sum...);\n        update(p, l, r);\n    }\n    Index range_left_search(Index\
    \ L, Index R, Index l, Index r, node *p, const auto &condition, auto... tag_sum)\
    \ {\n        if constexpr (!dynamic) if (!p) return R;\n        if (r - l == 1)\
    \ {\n            if (!condition([&]{\n                if constexpr (pushdown)\
    \ return p->val;\n                else {\n                    Value res = p->get_val();\n\
    \                    ((res += tag_sum), ...);\n                    return res;\n\
    \                }\n            }()))\n                return R;\n           \
    \ return l;\n        }\n        Index mid = std::midpoint(l, r);\n        if constexpr\
    \ (hasTag && pushdown) p->down(l, r);\n        if constexpr (!pushdown) ((tag_sum\
    \ += p->lazy), ...);\n        if (L <= l && R >= r) {\n            if (p->l &&\
    \ condition([&]{\n                if constexpr (pushdown) return p->l->val;\n\
    \                else {\n                    Value res = p->l->get_val();\n  \
    \                  ((res += tag_sum), ...);\n                    return res;\n\
    \                }\n            }()))\n                return range_left_search(L,\
    \ R, l, mid, p->l, condition, tag_sum...);\n            return range_left_search(L,\
    \ R, mid, r, p->r, condition, tag_sum...);\n        }\n        Index left = R;\n\
    \        if (L < mid) left = range_left_search(L, R, l, mid, p->l, condition,\
    \ tag_sum...);\n        if (left == R) {\n            if (R > mid) return range_left_search(L,\
    \ R, mid, r, p->r, condition, tag_sum...);\n            return R;\n        }\n\
    \        return left;\n    }\n    Index range_right_search(Index L, Index R, Index\
    \ l, Index r, node *p, const auto &condition, auto... tag_sum) {\n        if constexpr\
    \ (!dynamic) if (!p) return L - 1;\n        if (r - l == 1) {\n            if\
    \ (!condition([&]{\n                if constexpr (pushdown) return p->val;\n \
    \               else {\n                    Value res = p->get_val();\n      \
    \              ((res += tag_sum), ...);\n                    return res;\n   \
    \             }\n            }()))\n                return L - 1;\n          \
    \  return l;\n        }\n        Index mid = std::midpoint(l, r);\n        if\
    \ constexpr (hasTag && pushdown) p->down(l, r);\n        if constexpr (!pushdown)\
    \ ((tag_sum += p->lazy), ...);\n        if (L <= l && R >= r) {\n            if\
    \ (p->r && condition([&]{\n                if constexpr (pushdown) return p->r->val;\n\
    \                else {\n                    Value res = p->r->get_val();\n  \
    \                  ((res += tag_sum), ...);\n                    return res;\n\
    \                }\n            }()))\n                return range_right_search(L,\
    \ R, mid, r, p->r, condition, tag_sum...);\n            return range_right_search(L,\
    \ R, l, mid, p->l, condition, tag_sum...);\n        }\n        Index right = L\
    \ - 1;\n        if (R > mid) right = range_right_search(L, R, mid, r, p->r, condition,\
    \ tag_sum...);\n        if (right == L - 1) {\n            if (L < mid) return\
    \ range_right_search(L, R, l, mid, p->l, condition, tag_sum...);\n           \
    \ return L - 1;\n        }\n        return right;\n    }\n    Value get(Index\
    \ x, Index l, Index r, node *p) {\n        std::conditional_t<!pushdown, Tag,\
    \ Empty> tag{};\n        while (p && r - l > 1) {\n            if constexpr (hasTag\
    \ && pushdown) p->down(l, r);\n            if constexpr (!pushdown) tag += p->lazy;\n\
    \            Index mid = std::midpoint(l, r);\n            if (x < mid) r = mid,\
    \ p = p->l;\n            else l = mid, p = p->r;\n        }\n        Value res\
    \ = [&]() -> Value {\n            if (p) return p->get_val();\n            if\
    \ constexpr (hasGet) return Value::get(x, x + 1);\n            else return Value();\n\
    \        }();\n        if constexpr (!pushdown) res += tag;\n        return res;\n\
    \    }\n    void range_copy(Index L, Index R, Index l, Index r, node *&p, node\
    \ *&q) requires (pushdown && persistent) {\n        if (L <= l && R >= r)\n  \
    \          return p = q, void();\n        if constexpr (dynamic || persistent)\
    \ check_node(p, l, r);\n        if constexpr (hasTag && pushdown) p->down(l, r),\
    \ q->down(l, r);\n        Index mid = std::midpoint(l, r);\n        if (L < mid)\
    \ range_copy(L, R, l, mid, p->l, q->l);\n        if (R > mid) range_copy(L, R,\
    \ mid, r, p->r, q->r);\n        update(p, l, r);\n    }\n    void printnode(Index\
    \ l, Index r, node *p) {\n        std::cerr << \"[\" << l << \", \" << r << \"\
    ): \";\n        if constexpr (hasTag) std::cerr << \"val = \" << p->val << \"\
    , tag = \" << p->lazy;\n        else std::cerr << p->val;\n        std::cerr <<\
    \ \"\\n\";\n    }\n    void printinfo(Index L, Index R, Index l, Index r, node\
    \ *p) {\n        printnode(l, r, p);\n        if (L <= l && R >= r)\n        \
    \    return;\n        Index mid = std::midpoint(l, r);\n        if (L < mid) printinfo(L,\
    \ R, l, mid, p->l);\n        if (R > mid) printinfo(L, R, mid, r, p->r);\n   \
    \ }\n    void printall(Index l, Index r, node *p) {\n        printnode(l, r, p);\n\
    \        if (r - l == 1) return;\n        Index mid = std::midpoint(l, r);\n \
    \       printall(l, mid, p->l);\n        printall(mid, r, p->r);\n    }\npublic:\n\
    \    PointerSegmentTree(const std::vector<Value> &data): n(data.size()), root(nullptr)\
    \ { \n        initialize(0, n, root, data);\n    }\n    PointerSegmentTree(Index\
    \ size) requires (!dynamic) : PointerSegmentTree(std::vector<Value>(size)) {}\n\
    \    PointerSegmentTree(Index size = 0) requires (dynamic || persistent) : n(size),\
    \ root(nullptr) {}\n    Value get(Index x) {\n        assert(0 <= x && x < n);\n\
    \        return get(x, 0, n, root);\n    }\n    Value range_prod(Index l, Index\
    \ r) {\n        assert(0 <= l && r <= n);\n        assert(l <= r);\n        if\
    \ (l == r) return Value();\n        return range_prod(l, r, 0, n, root);\n   \
    \ }\n    void modify(Index x, const Value &v) {\n        assert(0 <= x && x <\
    \ n);\n        modify(x, 0, n, root, v);\n    }\n    void transform(Index x, const\
    \ auto &func) {\n        assert(0 <= x && x < n);\n        transform(x, 0, n,\
    \ root, func);\n    }\n    void range_transform(Index l, Index r, const auto &tag)\
    \ requires (hasTag) {\n        assert(0 <= l && r <= n);\n        assert(l <=\
    \ r);\n        if (l < r)\n            range_transform(l, r, 0, n, root, tag);\n\
    \    }\n    void range_transform_beats(Index l, Index r, const auto &tag, const\
    \ auto &tag_condition) requires (hasTag) {\n        assert(0 <= l && r <= n);\n\
    \        assert(l <= r);\n        if (l < r)\n            range_transform_beats(l,\
    \ r, 0, n, root, tag, tag_condition);\n    }\n    /*\n       For the given element\
    \ range [l, r)\n       Perform segment tree binary search within the range with\
    \ left half first \n       return fail if the node is empty\n     */\n    Index\
    \ range_left_search(const auto &condition, Index l = -1, Index r = -1) {\n   \
    \     if (l == -1 && r == -1) l = 0, r = n;\n        assert(0 <= l && r <= n);\n\
    \        assert(l <= r);\n        if (l == r) return r;\n        return range_left_search(l,\
    \ r, 0, n, root, condition);\n    }\n    /*\n       For the given element range\
    \ (l, r]\n       Perform segment tree binary search within the range with right\
    \ half first \n     */\n    Index range_right_search(const auto &condition, Index\
    \ l = -1, Index r = -1) {\n        if (l == -1 && r == -1) l = -1, r = n - 1;\n\
    \        ++l, ++r;\n        assert(0 <= l && r <= n);\n        assert(l <= r);\n\
    \        if (l == r) return l - 1;\n        return range_right_search(l, r, 0,\
    \ n, root, condition);\n    }\n    void range_copy(Index l, Index r, PointerSegmentTree\
    \ &other) requires (pushdown && persistent) {\n        assert(0 <= l && r <= n);\n\
    \        assert(l <= r);\n        if (l < r)\n            range_copy(l, r, 0,\
    \ n, root, other.root);\n    }\n    void printinfo(Index l, Index r) {\n     \
    \   assert(0 <= l && r <= n);\n        assert(l <= r);\n        std::cerr << \"\
    \\e[1;33mInfo [\" << l << \", \" << r << \"):\\n\";\n        if (l < r) \n   \
    \         printinfo(l, r, 0, n, root);\n        std::cerr << \"\\e[0m\\n\";\n\
    \    }\n    void printall() {\n        std::cerr << \"\\e[1;33mInfo all:\\n\"\
    ;\n        printall(0, n, root);\n        std::cerr << \"\\e[0m\\n\";\n    }\n\
    };\n"
  code: "#pragma once\n\n#include \"DataStructure/DefaultAllocator.hpp\"\n#include\
    \ \"Algebra/ValidOperation.hpp\"\n\ntemplate<typename Value = int, typename Tag\
    \ = void, bool pushdown = true, template<typename> class Allocator = DefaultAllocator,\
    \ bool dynamic = false, bool persistent = false, typename Index = int>\nclass\
    \ PointerSegmentTree {\n    static_assert(std::signed_integral<Index>);\n    static\
    \ constexpr bool hasTag = !std::is_same_v<Tag, void>;\n    static constexpr bool\
    \ hasGet = requires(Index l, Index r) { Value::get(l, r); };\n    static_assert(pushdown\
    \ || hasTag, \"Lazy tag must exist when pushdown is false\");\n    static_assert(!hasTag\
    \ || (AssignAddable<Value, Tag> && AssignAddable<Tag, Tag>));\n    Index n;\n\
    \    struct Empty {};\n    template <bool Condition, typename T>\n    static auto\
    \ get_default() {\n        if constexpr (Condition) return T();\n        else\
    \ return Empty{};\n    }\n    struct node {\n        node *l = nullptr, *r = nullptr;\n\
    \        Value val;\n        [[no_unique_address]] std::conditional_t<hasTag,\
    \ Tag, Empty> lazy = get_default<hasTag, Tag>();\n        Value get_val() {\n\
    \            if constexpr (pushdown) return val;\n            else {\n       \
    \         Value res = val;\n                res += lazy;\n                return\
    \ res;\n            }\n        }\n        void up() {\n            if constexpr\
    \ (dynamic) {\n                val = Value();\n                if (l) val = l->get_val();\n\
    \                if (r) val = val + r->get_val();\n            }\n           \
    \ else {\n                val = l->get_val() + r->get_val();\n            }\n\
    \        }\n        void up(Index lft, Index rgt) requires (dynamic && hasGet)\
    \ {\n            Index mid = std::midpoint(lft, rgt);\n            if (l) val\
    \ = l->get_val();\n            else val = Value::get(lft, mid);\n            if\
    \ (r) val = val + r->get_val();\n            else val = val + Value::get(mid,\
    \ rgt);\n        }\n        void give_tag(const auto &tag) requires (hasTag) {\n\
    \            if constexpr (pushdown) val += tag;\n            lazy += tag;\n \
    \       }\n        void down(Index lbnd, Index rbnd) requires (hasTag && pushdown)\
    \ {\n            bool need_tag = false;\n            if constexpr (hasTag) { \n\
    \                if constexpr (std::equality_comparable<Tag>) need_tag = (lazy\
    \ != Tag());\n                else need_tag = true;\n            }\n         \
    \   if (!need_tag) return;\n            if constexpr (dynamic || persistent) {\n\
    \                Index mid = std::midpoint(lbnd, rbnd);\n                check_node(l,\
    \ lbnd, mid);\n                check_node(r, mid, rbnd);\n            }\n    \
    \        l->give_tag(lazy);\n            r->give_tag(lazy);\n            lazy\
    \ = Tag();\n        }\n        node() = default;\n        node(const auto &v)\
    \ : val(v) {}\n    };\n    node *root = nullptr;\n    using NodeAlloc = Allocator<node>;\n\
    \    void initialize(Index l, Index r, node *&p, const std::vector<Value> &data)\
    \ {\n        if (r - l == 1) \n            return p = NodeAlloc::allocate(data[l]),\
    \ void();\n        p = NodeAlloc::allocate();\n        Index mid = std::midpoint(l,\
    \ r);\n        initialize(l, mid, p->l, data);\n        initialize(mid, r, p->r,\
    \ data);\n        p->up();\n    }\n    static void check_node(node *&p, Index\
    \ l, Index r) requires (dynamic || persistent) {\n        bool allocated = false;\
    \ \n        if constexpr (dynamic) if (!p) {\n            allocated = true;\n\
    \            if constexpr (hasGet) p = NodeAlloc::allocate(Value::get(l, r));\n\
    \            else p = NodeAlloc::allocate();\n        }\n        if constexpr\
    \ (persistent) if (!allocated) p = NodeAlloc::allocate(*p);\n    }\n    Value\
    \ range_prod(Index L, Index R, Index l, Index r, node *p) {\n        if constexpr\
    \ (dynamic) {\n            if (!p) {\n                if constexpr (hasGet) return\
    \ Value::get(std::max(L, l), std::min(R, r));\n                return Value();\n\
    \            }\n        }\n        if (L <= l && R >= r)\n            return p->get_val();\n\
    \        if constexpr (hasTag && pushdown) p->down(l, r);\n        Index mid =\
    \ std::midpoint(l, r);\n        if constexpr (pushdown) {\n            if (R <=\
    \ mid) return range_prod(L, R, l, mid, p->l);\n            if (L >= mid) return\
    \ range_prod(L, R, mid, r, p->r);\n            return range_prod(L, R, l, mid,\
    \ p->l) + range_prod(L, R, mid, r, p->r); \n        }\n        else {\n      \
    \      Value res = R <= mid ? range_prod(L, R, l, mid, p->l) :\n             \
    \           L >= mid ? range_prod(L, R, mid, r, p->r) :\n                    \
    \    range_prod(L, R, l, mid, p->l) + range_prod(L, R, mid, r, p->r);\n      \
    \      res += p->lazy;\n            return res;\n        }\n    }\n    void update(node\
    \ *&p, Index l, Index r) {\n        if constexpr (dynamic && hasGet) p->up(l,\
    \ r);\n        else p->up();\n    }\n    void modify(Index x, Index l, Index r,\
    \ node *&p, const Value &v) {\n        if constexpr (dynamic || persistent) check_node(p,\
    \ l, r);\n        if (r - l == 1)\n            return p->val = v, void();\n  \
    \      if constexpr (hasTag && pushdown) p->down(l, r);\n        Index mid = std::midpoint(l,\
    \ r);\n        if constexpr (pushdown) {\n            if (x < mid) modify(x, l,\
    \ mid, p->l, v);\n            else modify(x, mid, r, p->r, v);\n        }\n  \
    \      else {\n            static_assert(AssignSubtractable<Value, Tag>);\n  \
    \          Value nv = v;\n            nv -= p->lazy;\n            if (x < mid)\
    \ modify(x, l, mid, p->l, nv);\n            else modify(x, mid, r, p->r, nv);\n\
    \        }\n        update(p, l, r);\n    }\n    void transform(Index x, Index\
    \ l, Index r, node *&p, const auto &func) {\n        if constexpr (dynamic ||\
    \ persistent) check_node(p, l, r);\n        if (r - l == 1)\n            return\
    \ func(p->val), void();\n        if constexpr (hasTag && pushdown) p->down(l,\
    \ r);\n        Index mid = std::midpoint(l, r);\n        if (x < mid) transform(x,\
    \ l, mid, p->l, func);\n        else transform(x, mid, r, p->r, func);\n     \
    \   update(p, l, r);\n    }\n    void range_transform(Index L, Index R, Index\
    \ l, Index r, node *&p, const auto &tag) requires (hasTag) {\n        if constexpr\
    \ (dynamic || persistent) check_node(p, l, r);\n        if (L <= l && R >= r)\n\
    \            return p->give_tag(tag);\n        if constexpr (pushdown) p->down(l,\
    \ r);\n        Index mid = std::midpoint(l, r);\n        if (L < mid) range_transform(L,\
    \ R, l, mid, p->l, tag);\n        if (R > mid) range_transform(L, R, mid, r, p->r,\
    \ tag);\n        update(p, l, r);\n    }\n    void range_transform_beats(Index\
    \ L, Index R, Index l, Index r, node *&p, const auto &tag, const auto &tag_condition,\
    \ auto... tag_sum) requires (hasTag) {\n        if constexpr (dynamic || persistent)\
    \ check_node(p, l, r);\n        if (L <= l && R >= r && tag_condition([&]{\n \
    \           if constexpr (pushdown) return p->val;\n            else {\n     \
    \           Value res = p->get_val();\n                ((res += tag_sum), ...);\n\
    \                return res;\n            }\n        }()))\n            return\
    \ p->give_tag(tag);\n        assert(r - l > 1);\n        if constexpr (pushdown)\
    \ p->down(l, r);\n        else ((tag_sum += p->lazy), ...);\n        Index mid\
    \ = std::midpoint(l, r);\n        if (L < mid) range_transform_beats(L, R, l,\
    \ mid, p->l, tag, tag_condition, tag_sum...);\n        if (R > mid) range_transform_beats(L,\
    \ R, mid, r, p->r, tag, tag_condition, tag_sum...);\n        update(p, l, r);\n\
    \    }\n    Index range_left_search(Index L, Index R, Index l, Index r, node *p,\
    \ const auto &condition, auto... tag_sum) {\n        if constexpr (!dynamic) if\
    \ (!p) return R;\n        if (r - l == 1) {\n            if (!condition([&]{\n\
    \                if constexpr (pushdown) return p->val;\n                else\
    \ {\n                    Value res = p->get_val();\n                    ((res\
    \ += tag_sum), ...);\n                    return res;\n                }\n   \
    \         }()))\n                return R;\n            return l;\n        }\n\
    \        Index mid = std::midpoint(l, r);\n        if constexpr (hasTag && pushdown)\
    \ p->down(l, r);\n        if constexpr (!pushdown) ((tag_sum += p->lazy), ...);\n\
    \        if (L <= l && R >= r) {\n            if (p->l && condition([&]{\n   \
    \             if constexpr (pushdown) return p->l->val;\n                else\
    \ {\n                    Value res = p->l->get_val();\n                    ((res\
    \ += tag_sum), ...);\n                    return res;\n                }\n   \
    \         }()))\n                return range_left_search(L, R, l, mid, p->l,\
    \ condition, tag_sum...);\n            return range_left_search(L, R, mid, r,\
    \ p->r, condition, tag_sum...);\n        }\n        Index left = R;\n        if\
    \ (L < mid) left = range_left_search(L, R, l, mid, p->l, condition, tag_sum...);\n\
    \        if (left == R) {\n            if (R > mid) return range_left_search(L,\
    \ R, mid, r, p->r, condition, tag_sum...);\n            return R;\n        }\n\
    \        return left;\n    }\n    Index range_right_search(Index L, Index R, Index\
    \ l, Index r, node *p, const auto &condition, auto... tag_sum) {\n        if constexpr\
    \ (!dynamic) if (!p) return L - 1;\n        if (r - l == 1) {\n            if\
    \ (!condition([&]{\n                if constexpr (pushdown) return p->val;\n \
    \               else {\n                    Value res = p->get_val();\n      \
    \              ((res += tag_sum), ...);\n                    return res;\n   \
    \             }\n            }()))\n                return L - 1;\n          \
    \  return l;\n        }\n        Index mid = std::midpoint(l, r);\n        if\
    \ constexpr (hasTag && pushdown) p->down(l, r);\n        if constexpr (!pushdown)\
    \ ((tag_sum += p->lazy), ...);\n        if (L <= l && R >= r) {\n            if\
    \ (p->r && condition([&]{\n                if constexpr (pushdown) return p->r->val;\n\
    \                else {\n                    Value res = p->r->get_val();\n  \
    \                  ((res += tag_sum), ...);\n                    return res;\n\
    \                }\n            }()))\n                return range_right_search(L,\
    \ R, mid, r, p->r, condition, tag_sum...);\n            return range_right_search(L,\
    \ R, l, mid, p->l, condition, tag_sum...);\n        }\n        Index right = L\
    \ - 1;\n        if (R > mid) right = range_right_search(L, R, mid, r, p->r, condition,\
    \ tag_sum...);\n        if (right == L - 1) {\n            if (L < mid) return\
    \ range_right_search(L, R, l, mid, p->l, condition, tag_sum...);\n           \
    \ return L - 1;\n        }\n        return right;\n    }\n    Value get(Index\
    \ x, Index l, Index r, node *p) {\n        std::conditional_t<!pushdown, Tag,\
    \ Empty> tag{};\n        while (p && r - l > 1) {\n            if constexpr (hasTag\
    \ && pushdown) p->down(l, r);\n            if constexpr (!pushdown) tag += p->lazy;\n\
    \            Index mid = std::midpoint(l, r);\n            if (x < mid) r = mid,\
    \ p = p->l;\n            else l = mid, p = p->r;\n        }\n        Value res\
    \ = [&]() -> Value {\n            if (p) return p->get_val();\n            if\
    \ constexpr (hasGet) return Value::get(x, x + 1);\n            else return Value();\n\
    \        }();\n        if constexpr (!pushdown) res += tag;\n        return res;\n\
    \    }\n    void range_copy(Index L, Index R, Index l, Index r, node *&p, node\
    \ *&q) requires (pushdown && persistent) {\n        if (L <= l && R >= r)\n  \
    \          return p = q, void();\n        if constexpr (dynamic || persistent)\
    \ check_node(p, l, r);\n        if constexpr (hasTag && pushdown) p->down(l, r),\
    \ q->down(l, r);\n        Index mid = std::midpoint(l, r);\n        if (L < mid)\
    \ range_copy(L, R, l, mid, p->l, q->l);\n        if (R > mid) range_copy(L, R,\
    \ mid, r, p->r, q->r);\n        update(p, l, r);\n    }\n    void printnode(Index\
    \ l, Index r, node *p) {\n        std::cerr << \"[\" << l << \", \" << r << \"\
    ): \";\n        if constexpr (hasTag) std::cerr << \"val = \" << p->val << \"\
    , tag = \" << p->lazy;\n        else std::cerr << p->val;\n        std::cerr <<\
    \ \"\\n\";\n    }\n    void printinfo(Index L, Index R, Index l, Index r, node\
    \ *p) {\n        printnode(l, r, p);\n        if (L <= l && R >= r)\n        \
    \    return;\n        Index mid = std::midpoint(l, r);\n        if (L < mid) printinfo(L,\
    \ R, l, mid, p->l);\n        if (R > mid) printinfo(L, R, mid, r, p->r);\n   \
    \ }\n    void printall(Index l, Index r, node *p) {\n        printnode(l, r, p);\n\
    \        if (r - l == 1) return;\n        Index mid = std::midpoint(l, r);\n \
    \       printall(l, mid, p->l);\n        printall(mid, r, p->r);\n    }\npublic:\n\
    \    PointerSegmentTree(const std::vector<Value> &data): n(data.size()), root(nullptr)\
    \ { \n        initialize(0, n, root, data);\n    }\n    PointerSegmentTree(Index\
    \ size) requires (!dynamic) : PointerSegmentTree(std::vector<Value>(size)) {}\n\
    \    PointerSegmentTree(Index size = 0) requires (dynamic || persistent) : n(size),\
    \ root(nullptr) {}\n    Value get(Index x) {\n        assert(0 <= x && x < n);\n\
    \        return get(x, 0, n, root);\n    }\n    Value range_prod(Index l, Index\
    \ r) {\n        assert(0 <= l && r <= n);\n        assert(l <= r);\n        if\
    \ (l == r) return Value();\n        return range_prod(l, r, 0, n, root);\n   \
    \ }\n    void modify(Index x, const Value &v) {\n        assert(0 <= x && x <\
    \ n);\n        modify(x, 0, n, root, v);\n    }\n    void transform(Index x, const\
    \ auto &func) {\n        assert(0 <= x && x < n);\n        transform(x, 0, n,\
    \ root, func);\n    }\n    void range_transform(Index l, Index r, const auto &tag)\
    \ requires (hasTag) {\n        assert(0 <= l && r <= n);\n        assert(l <=\
    \ r);\n        if (l < r)\n            range_transform(l, r, 0, n, root, tag);\n\
    \    }\n    void range_transform_beats(Index l, Index r, const auto &tag, const\
    \ auto &tag_condition) requires (hasTag) {\n        assert(0 <= l && r <= n);\n\
    \        assert(l <= r);\n        if (l < r)\n            range_transform_beats(l,\
    \ r, 0, n, root, tag, tag_condition);\n    }\n    /*\n       For the given element\
    \ range [l, r)\n       Perform segment tree binary search within the range with\
    \ left half first \n       return fail if the node is empty\n     */\n    Index\
    \ range_left_search(const auto &condition, Index l = -1, Index r = -1) {\n   \
    \     if (l == -1 && r == -1) l = 0, r = n;\n        assert(0 <= l && r <= n);\n\
    \        assert(l <= r);\n        if (l == r) return r;\n        return range_left_search(l,\
    \ r, 0, n, root, condition);\n    }\n    /*\n       For the given element range\
    \ (l, r]\n       Perform segment tree binary search within the range with right\
    \ half first \n     */\n    Index range_right_search(const auto &condition, Index\
    \ l = -1, Index r = -1) {\n        if (l == -1 && r == -1) l = -1, r = n - 1;\n\
    \        ++l, ++r;\n        assert(0 <= l && r <= n);\n        assert(l <= r);\n\
    \        if (l == r) return l - 1;\n        return range_right_search(l, r, 0,\
    \ n, root, condition);\n    }\n    void range_copy(Index l, Index r, PointerSegmentTree\
    \ &other) requires (pushdown && persistent) {\n        assert(0 <= l && r <= n);\n\
    \        assert(l <= r);\n        if (l < r)\n            range_copy(l, r, 0,\
    \ n, root, other.root);\n    }\n    void printinfo(Index l, Index r) {\n     \
    \   assert(0 <= l && r <= n);\n        assert(l <= r);\n        std::cerr << \"\
    \\e[1;33mInfo [\" << l << \", \" << r << \"):\\n\";\n        if (l < r) \n   \
    \         printinfo(l, r, 0, n, root);\n        std::cerr << \"\\e[0m\\n\";\n\
    \    }\n    void printall() {\n        std::cerr << \"\\e[1;33mInfo all:\\n\"\
    ;\n        printall(0, n, root);\n        std::cerr << \"\\e[0m\\n\";\n    }\n\
    };\n"
  dependsOn:
  - DataStructure/DefaultAllocator.hpp
  - Algebra/ValidOperation.hpp
  isVerificationFile: false
  path: DataStructure/PointerSegmentTree.hpp
  requiredBy: []
  timestamp: '2026-12-11 17:42:05+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/1_library_checker/data_structure/point_set_range_frequency.test.cpp
  - test/1_library_checker/data_structure/point_set_range_composite_pointer.test.cpp
  - test/1_library_checker/data_structure/range_affine_range_sum_large_array.test.cpp
  - test/1_library_checker/data_structure/persistent_range_affine_range_sum.test.cpp
  - test/1_library_checker/data_structure/point_set_range_composite_large_array.test.cpp
  - test/1_library_checker/data_structure/range_affine_range_sum_pointer.test.cpp
documentation_of: DataStructure/PointerSegmentTree.hpp
layout: document
title: Pointer Segment Tree
---

A pointer-based Segment Tree that supports dynamic node allocation, persistence, and various optimizations like tag permanentization.

## Template Parameters

```cpp
template<
    typename Value = int, 
    typename Tag = void, 
    bool pushdown = true, 
    template<typename> class Allocator = DefaultAllocator, 
    bool dynamic = false, 
    bool persistent = false,
    typename Index = int
>
class PointerSegmentTree;
```

* `Value`: The type of elements.
    * Must support associative property `operator+` for merging two `Value` objects (commutative or non-commutative depending on usage).
    * Must have a default constructor `Value()` acting as the identity element.
* `Tag`: The type of lazy tags.
    * Must support `operator+=` for tag composition (`Tag += Tag`) and applying to a value (`Value += Tag`).
    * Must have a default constructor `Tag()` acting as the identity tag.
* `pushdown`: If `true`, uses standard lazy propagation. If `false`, uses tag permanentization (requires commutative operations in some cases).
* `Allocator`: The allocator used for node management (e.g., `DefaultAllocator`, `PoolAllocator`, `StackPoolAllocator`).
* `dynamic`: If `true`, nodes are allocated only when needed (dynamic Segment Tree).
* `persistent`: If `true`, operations create new nodes to maintain previous versions (persistent Segment Tree).
* `Index` is a signed integer type for the size, positions, interval bounds and search results. For large domains, use matching argument types in `Value::get(Index l, Index r)` if provided.

```cpp
PointerSegmentTree<int, void, true, DefaultAllocator, true, false, long long> seg(1LL << 60);
```

---

## Constructor

```cpp
PointerSegmentTree(const vector<Value> &data);
PointerSegmentTree(Index size); // requires !dynamic
PointerSegmentTree(Index size = 0); // requires dynamic || persistent
```

* $O(N)$ for `vector` and `size` (non-dynamic) constructors.
* $O(1)$ for dynamic/persistent constructors.

---

## get

```cpp
Value get(Index x);
```

* $O(\log N)$ time

Returns the value at index `x`. For an unallocated node, the initial value is `Value::get(x, x + 1)` if available, otherwise `Value()`. Pending tags still apply.

---

## range_prod

```cpp
Value range_prod(Index l, Index r);
```

* `l` and `r` are $0$-indexed, representing the half-open interval `[l, r)`.
* $O(\log N)$ time

Returns the product (sum) of the range `[l, r)`. Returns `Value()` if `l == r`.

---

## modify

```cpp
void modify(Index x, const Value &v);
```

* $O(\log N)$ time

Sets the value at index `x` to `v`.

---

## transform

```cpp
void transform(Index x, const auto &func);
```

* `x` is $0$-indexed.
* `func` is a callable (e.g., lambda) that takes a `Value&`.
* $O(\log N)$ time

Applies `func(Value &node)` to the leaf node at index `x`.

---

## range_transform

```cpp
void range_transform(Index l, Index r, const auto &tag);
```

* Requires `Tag` not to be `void`.
* $O(\log N)$ time

Applies the lazy tag `tag` to the range `[l, r)`.

---

## range_transform_beats

```cpp
void range_transform_beats(Index l, Index r, const auto &tag, const auto &tag_condition);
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
Index range_left_search(const auto &condition, Index l = -1, Index r = -1);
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
Index range_right_search(const auto &condition, Index l = -1, Index r = -1);
```

* $O(\log N)$ time
* `condition`
    * A callable (e.g., lambda) that takes a `Value&`.
    * Return value: a `bool` value. `true` if the target is located within the node's subtree.

Perform segment tree binary search within the range $(l, r]$ with right half first.
* Return the found index; if not found, returns `l`.
* If `l` and `r` are not provided, searches the entire tree.

---

## range_copy

```cpp
void range_copy(Index l, Index r, PointerSegmentTree &other);
```

* Requires `pushdown && persistent`.
* $O(\log N)$ time

Copies the range `[l, r)` from `other` to this tree by sharing nodes.

---

## Debugging Methods

### printinfo
```cpp
void printinfo(Index l, Index r);
```
Prints detailed information (values and tags) for nodes covering the range `[l, r)`.

### printall
```cpp
void printall();
```
Prints information for all nodes in the Segment Tree.
