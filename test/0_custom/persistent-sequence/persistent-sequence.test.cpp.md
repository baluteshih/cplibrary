---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Algebra/ValidOperation.hpp
    title: Algebra/ValidOperation.hpp
  - icon: ':heavy_check_mark:'
    path: Algebra/size_value.hpp
    title: Algebra/size_value.hpp
  - icon: ':heavy_check_mark:'
    path: DataStructure/DefaultAllocator.hpp
    title: Default Allocator
  - icon: ':heavy_check_mark:'
    path: DataStructure/Treap.hpp
    title: Treap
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
    PROBLEM: persistent-sequence
    links: []
  bundledCode: "#line 1 \"test/0_custom/persistent-sequence/persistent-sequence.test.cpp\"\
    \n#define PROBLEM \"persistent-sequence\"\n#line 2 \"assumption.hpp\"\n\n#include\
    \ <cassert>\n#include <bits/stdc++.h>\n#line 3 \"test/0_custom/persistent-sequence/persistent-sequence.test.cpp\"\
    \n\n#line 2 \"DataStructure/Treap.hpp\"\n\n#line 2 \"DataStructure/DefaultAllocator.hpp\"\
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
    \ && !std::is_void_v<B> && requires(A a, B b) { a -= b; };\n#line 2 \"Algebra/size_value.hpp\"\
    \n\nstruct size_v {\n    int sz;\n    size_v(int sz_ = 0): sz(sz_) {}\n    size_v\
    \ operator+(const size_v &rhs) const {\n        return size_v(sz + rhs.sz);\n\
    \    }\n    int size() const {\n        return sz; \n    }\n    friend std::ostream&\
    \ operator<<(std::ostream& os, const size_v &v) {\n        os << v.sz;\n     \
    \   return os;\n    }\n};\n#line 6 \"DataStructure/Treap.hpp\"\n\n#ifndef RNGSEED\n\
    \    #define RNGSEED 880301\n#endif\n\ntemplate<typename Key = void, \n      \
    \   typename Value = size_v,\n         typename Tag = void, \n         bool Rev\
    \ = false,\n         template<typename> class Allocator = DefaultAllocator,\n\
    \         bool persistent = false,\n         bool managed = false\n>\nclass Treap\
    \ {\n    static constexpr bool hasKey = !std::is_void_v<Key>;\n    static constexpr\
    \ bool hasValue = !std::is_void_v<Value>;\n    static constexpr bool hasTag =\
    \ !std::is_void_v<Tag>;\n    static constexpr bool hasTagToKey = AssignAddable<Key,\
    \ Tag>;\n    static constexpr bool hasTagToValue = AssignAddable<Value, Tag>;\n\
    \    static constexpr bool usePri = !persistent;\n    static constexpr bool hasSize\
    \ = requires(Value v) { v.size(); };\n    static constexpr bool hasValueReverse\
    \ = requires(Value v) { v.reverse(); };\n    struct Empty {};\n    template <bool\
    \ Condition, typename T>\n    static auto get_default() {\n        if constexpr\
    \ (Condition) return T();\n        else return Empty{};\n    }\n    template <bool\
    \ Condition>\n    static auto get_pri() {\n        if constexpr (Condition) return\
    \ rng();\n        else return Empty{};\n    }\n    static_assert(hasKey || hasValue);\n\
    \    static_assert(!hasValue || Addable<Value, Value>);\n    static_assert(!hasTag\
    \ || (AssignAddable<Tag, Tag> && (hasTagToKey || hasTagToValue)));\n    static\
    \ inline std::conditional_t<!persistent, std::mt19937, std::mt19937_64> rng{RNGSEED};\n\
    \    struct node {\n        node *l = nullptr, *r = nullptr;\n        [[no_unique_address]]\
    \ std::conditional_t<!persistent, node*, Empty> f = get_default<!persistent, node*>();\n\
    \        [[no_unique_address]] std::conditional_t<hasKey, Key, Empty> key = get_default<hasKey,\
    \ Key>();\n        [[no_unique_address]] std::conditional_t<hasValue, Value, Empty>\
    \ org = get_default<hasValue, Value>();\n        [[no_unique_address]] std::conditional_t<hasValue,\
    \ Value, Empty> val = get_default<hasValue, Value>();\n        [[no_unique_address]]\
    \ std::conditional_t<hasTag, Tag, Empty> lazy = get_default<hasTag, Tag>();\n\
    \        [[no_unique_address]] std::conditional_t<Rev, int, Empty> rev = get_default<Rev,\
    \ int>();\n        [[no_unique_address]] std::conditional_t<usePri, unsigned,\
    \ Empty> pri = get_pri<usePri>();\n        [[no_unique_address]] std::conditional_t<managed\
    \ && persistent, unsigned, Empty> extra{};\n        void up() {\n            if\
    \ constexpr (hasValue) {\n                val = org;\n                if (l) val\
    \ = l->val + org;\n                if (r) val = val + r->val;\n            }\n\
    \            if constexpr (!persistent) {\n                f = nullptr;\n    \
    \            if (l) l->f = this;\n                if (r) r->f = this;\n      \
    \      }\n        }\n        void give_tag(const auto &tag) requires (hasTag)\
    \ {\n            if constexpr (hasTagToValue) {\n                org += tag; \n\
    \                val += tag;\n            }\n            if constexpr (hasTagToKey)\
    \ {\n                key += tag;\n            }\n            lazy += tag;\n  \
    \      }\n        void reverse() requires (Rev) {\n            rev ^= 1;\n   \
    \         if constexpr (hasValueReverse) {\n                org.reverse();\n \
    \               val.reverse();\n            }\n            std::swap(l, r);\n\
    \        }\n        void down() requires (hasTag || Rev) {\n            bool need_rev\
    \ = false;\n            if constexpr (Rev) need_rev = rev;\n            bool need_tag\
    \ = false;\n            if constexpr (hasTag) { \n                if constexpr\
    \ (std::equality_comparable<Tag>) need_tag = !(lazy == Tag());\n             \
    \   else need_tag = true;\n            }\n            if (!need_rev && !need_tag)\
    \ return;\n            if (l) {\n                if constexpr (persistent) l =\
    \ writable(l);\n                if constexpr (hasTag) if (need_tag) l->give_tag(lazy);\n\
    \                if constexpr (Rev) if (need_rev) l->reverse();\n            }\n\
    \            if (r) {\n                if constexpr (persistent) r = writable(r);\n\
    \                if constexpr (hasTag) if (need_tag) r->give_tag(lazy);\n    \
    \            if constexpr (Rev) if (need_rev) r->reverse();\n            }\n \
    \           if constexpr (hasTag) lazy = Tag();\n            if constexpr (Rev)\
    \ rev = 0;\n        }\n        node() = default;\n        node(const auto &v)\
    \ requires (!hasKey || !hasValue) {\n            if constexpr (hasKey) key = Key(v);\n\
    \            else org = val = Value(v);\n        }\n        node(const auto &k,\
    \ const auto &v) requires (hasKey && hasValue) : key(k), org(v), val(v) {\n  \
    \      }\n        friend std::ostream& operator<<(std::ostream& os, const node\
    \ &v) {\n            if constexpr (hasKey && hasValue) os << \"{key = \" << v.key\
    \ << \", org = \" << v.org << \"}\";\n            else if constexpr (hasKey) os\
    \ << v.key;\n            else os << v.org;\n            return os;\n        }\n\
    \        void debuginfo() const {\n            std::cerr << \"\\e[1;33minfo: \"\
    ;\n            auto printnode = [&](std::string name, node* ptr) {\n         \
    \       std::cerr << name << \": \";\n                if (ptr) std::cerr << *ptr;\n\
    \                else std::cerr << \"null\";\n            };\n            printnode(\"\
    l\", l), std::cerr << \", \";\n            printnode(\"r\", r), std::cerr << \"\
    , \";\n            if constexpr (!persistent) printnode(\"f\", f);\n         \
    \   std::cerr << \"\\e[0m\\n\";\n        }\n    };\n    using NodeAlloc = Allocator<node>;\n\
    \    node *root = nullptr;\n    static node *copy_tree(node *p, node *parent =\
    \ nullptr) requires (managed) {\n        if (!p) return nullptr;\n        if constexpr\
    \ (persistent) {\n            ++p->extra;\n            return p;\n        }\n\
    \        else {\n            node *q = NodeAlloc::allocate(*p);\n            q->l\
    \ = copy_tree(p->l, q);\n            q->r = copy_tree(p->r, q);\n            q->f\
    \ = parent;\n            return q;\n        }\n    }\n    static node *writable(node\
    \ *p) requires (persistent) {\n        if constexpr (!managed) return NodeAlloc::allocate(*p);\n\
    \        else {\n            if (!p->extra) return p;\n            node *q = NodeAlloc::allocate(*p);\n\
    \            --p->extra;\n            q->extra = 0;\n            q->l = copy_tree(p->l);\n\
    \            q->r = copy_tree(p->r);\n            return q;\n        }\n    }\n\
    \    static void split(node *source, node *&left, node *&right, const auto &condition)\
    \ {\n        if (!source) return left = right = nullptr, void();\n        if constexpr\
    \ (persistent) source = writable(source);\n        if constexpr (hasTag || Rev)\
    \ source->down();\n        if (condition(source)) {\n            left = source;\n\
    \            split(source->r, left->r, right, condition);\n            left->up();\n\
    \        }\n        else {\n            right = source;\n            split(source->l,\
    \ left, right->l, condition);\n            right->up();\n        }\n    }\n  \
    \  static void split_value(node *source, node *&left, node *&right, const auto\
    \ &left_product, const auto &condition) requires (hasValue) {\n        if (!source)\
    \ return left = right = nullptr, void();\n        if constexpr (persistent) source\
    \ = writable(source);\n        if constexpr (hasTag || Rev) source->down();\n\
    \        Value current = left_product + get_val(source->l) + source->org;\n  \
    \      if (condition(current)) {\n            left = source;\n            split_value(source->r,\
    \ left->r, right, current, condition);\n            left->up();\n        }\n \
    \       else {\n            right = source;\n            split_value(source->l,\
    \ left, right->l, left_product, condition);\n            right->up();\n      \
    \  }\n    }\n    static Value prefix_product(node *source, const auto &condition)\
    \ requires (hasValue) {\n        if (!source) return Value();\n        if constexpr\
    \ (hasTag || Rev) source->down();\n        if (condition(source))\n          \
    \  return get_val(source->l) + source->org + prefix_product(source->r, condition);\n\
    \        return prefix_product(source->l, condition);\n    }\n    static Value\
    \ prefix_product_cond(node *source, const auto &left_product, const auto &condition)\
    \ requires (hasValue) {\n        if (!source) return left_product;\n        if\
    \ constexpr (hasTag || Rev) source->down();\n        Value current = left_product\
    \ + get_val(source->l) + source->org;\n        if (condition(current))\n     \
    \       return prefix_product_cond(source->r, current, condition);\n        return\
    \ prefix_product_cond(source->l, left_product, condition);\n    }\n    static\
    \ node *merge(node *left, node *right) {\n        if (!left || !right) return\
    \ left ? left : right;\n        bool useleft = true;\n        if constexpr (usePri)\n\
    \            useleft = left->pri < right->pri;\n        else\n            useleft\
    \ = rng() % (get_size(left) + get_size(right)) < get_size(left);\n        if (useleft)\
    \ {\n            if constexpr (persistent) left = writable(left);\n          \
    \  if constexpr (hasTag || Rev) left->down();\n            left->r = merge(left->r,\
    \ right);\n            left->up();\n            return left;\n        }\n    \
    \    if constexpr (persistent) right = writable(right);\n        if constexpr\
    \ (hasTag || Rev) right->down();\n        right->l = merge(left, right->l);\n\
    \        right->up();\n        return right;\n    }\n    static Key get_key(node\
    \ *a) requires (hasKey) {\n        return get_key(a, Key());\n    }\n    static\
    \ Key get_key(node *a, auto Default) requires (hasKey) {\n        return a ? a->key\
    \ : Default;\n    }\n    static Value get_org(node *a) requires (hasValue) {\n\
    \        return a ? a->org : Value();\n    }\n    static Value get_org(node *a,\
    \ auto Default) requires (hasValue) {\n        return a ? a->org : Default;\n\
    \    }\n    static Value get_val(node *a) requires (hasValue) {\n        return\
    \ a ? a->val : Value();\n    }\n    static Value get_val(node *a, Value Default)\
    \ requires (hasValue) {\n        return a ? a->val : Default;\n    }\n    static\
    \ size_t get_size(node *a) requires (hasSize) { \n        return a ? a->val.size()\
    \ : 0;\n    }\n    static void free(node *&ptr) requires (!persistent || managed)\
    \ {\n        if (ptr == nullptr) return;\n        if constexpr (persistent) {\n\
    \            if (ptr->extra) {\n                --ptr->extra;\n              \
    \  ptr = nullptr;\n                return;\n            }\n        }\n       \
    \ free(ptr->l);\n        free(ptr->r);\n        NodeAlloc::deallocate(ptr);\n\
    \        ptr = nullptr;\n    }\n    static node* find_min(node *start) {\n   \
    \     if (!start) return nullptr;\n        node *res = start;\n        while (true)\
    \ {\n            if constexpr (hasTag || Rev) res->down();\n            if (res->l)\
    \ res = res->l;\n            else break;\n        }\n        return res;\n   \
    \ }\n    node* find_min() const {\n        return find_min(root);\n    }\n   \
    \ static node* find_max(node *start) {\n        if (!start) return nullptr;\n\
    \        node *res = start;\n        while (true) {\n            if constexpr\
    \ (hasTag || Rev) res->down();\n            if (res->r) res = res->r;\n      \
    \      else break;\n        }\n        return res;\n    }\n    node* find_max()\
    \ const {\n        return find_max(root);\n    }\n    static void access(node\
    \ *ptr) requires (!persistent) {\n        assert(ptr != nullptr);\n        if\
    \ (ptr->f != nullptr)\n            access(ptr->f);\n        if constexpr (hasTag\
    \ || Rev) ptr->down();\n    }\n    static node* find_next(node *ptr) requires\
    \ (!persistent) {\n        assert(ptr != nullptr);\n        access(ptr);\n   \
    \     if (ptr->r != nullptr)\n            return find_min(ptr->r);\n        while\
    \ (ptr->f != nullptr && ptr->f->r == ptr)\n            ptr = ptr->f;\n       \
    \ if (ptr->f == nullptr) return nullptr;\n        return ptr->f;\n    }\n    static\
    \ node* find_prev(node *ptr) requires (!persistent) {\n        assert(ptr != nullptr);\n\
    \        access(ptr);\n        if (ptr->l != nullptr)\n            return find_max(ptr->l);\n\
    \        while (ptr->f != nullptr && ptr->f->l == ptr)\n            ptr = ptr->f;\n\
    \        assert(ptr->f != nullptr);\n        return ptr->f;\n    }\n    node *find(const\
    \ auto &condition) {\n        node *cur = root, *res = nullptr;\n        while\
    \ (cur != nullptr) {\n            if constexpr (hasTag || Rev) cur->down();\n\
    \            if (condition(cur))\n                cur = cur->r;\n            else\
    \ {\n                res = cur;\n                cur = cur->l;\n            }\n\
    \        }\n        return res;\n    }\n    node *find_value(const auto &condition)\
    \ {\n        node *cur = root, *res = nullptr;\n        Value left_product = Value();\n\
    \        while (cur != nullptr) {\n            if constexpr (hasTag || Rev) cur->down();\n\
    \            Value current = left_product + get_val(cur->l) + cur->org; \n   \
    \         if (condition(current)) {\n                cur = cur->r;\n         \
    \       left_product = current;\n            }\n            else {\n         \
    \       res = cur;\n                cur = cur->l;\n            }\n        }\n\
    \        return res;\n    }\npublic:\n    Treap() = default;\n    Treap(const\
    \ Treap&) requires (!managed) = default;\n    Treap& operator=(const Treap&) requires\
    \ (!managed) = default;\n    ~Treap() requires (!managed) = default;\n    Treap(const\
    \ Treap &rhs) requires (managed) : root(copy_tree(rhs.root)) {}\n    Treap(Treap\
    \ &&rhs) noexcept requires (managed) : root(std::exchange(rhs.root, nullptr))\
    \ {}\n    Treap& operator=(Treap rhs) requires (managed) {\n        swap(rhs);\n\
    \        return *this;\n    }\n    ~Treap() requires (managed) { free(root); }\n\
    \    Treap(node *root_) : root(root_) {}\n    Treap(const auto &v) requires (!hasKey\
    \ || !hasValue) : root(NodeAlloc::allocate(v)) {}\n    Treap(const auto &k, const\
    \ auto &v) requires (hasKey && hasValue) : root(NodeAlloc::allocate(k, v)) {}\n\
    \    void destruct() requires (!persistent) {\n        free(root);\n    }\n  \
    \  void reverse() requires (Rev) {\n        if (root) {\n            if constexpr\
    \ (persistent) root = writable(root);\n            root->reverse();\n        }\n\
    \    }\n    void transform(const auto &tag) requires (hasTag) {\n        if (root)\
    \ {\n            if constexpr (persistent) root = writable(root);\n          \
    \  root->give_tag(tag);\n        }\n    }\n    Treap& left_merge(auto&& left)\
    \ requires std::same_as<std::decay_t<decltype(left)>, Treap> {\n        root =\
    \ merge(left.root, root);\n        left.root = nullptr;\n        return *this;\n\
    \    }\n    Treap& right_merge(auto&& right) requires std::same_as<std::decay_t<decltype(right)>,\
    \ Treap> {\n        root = merge(root, right.root);\n        right.root = nullptr;\n\
    \        return *this;\n    }\n    static Treap merge(auto&& left, auto&& right)\
    \ \n        requires (std::same_as<std::decay_t<decltype(left)>, Treap> &&\n \
    \                 std::same_as<std::decay_t<decltype(right)>, Treap>) {\n    \
    \    Treap res(merge(left.root, right.root));\n        left.root = right.root\
    \ = nullptr;\n        return res;\n    }\n    void swap(Treap &rhs) {\n      \
    \  std::swap(root, rhs.root);\n    }\n    bool empty() {\n        return root\
    \ == nullptr;\n    }\n    int size() requires (hasSize) {\n        return get_size(root);\n\
    \    }\n    void push_back(const auto &v) {\n        right_merge(Treap(v));\n\
    \    }\n    void push_back(const auto &k, const auto &v) requires (hasKey && hasValue)\
    \ {\n        right_merge(Treap(k, v));\n    }\n    void push_front(const auto\
    \ &v) {\n        left_merge(Treap(v)); \n    }\n    void push_front(const auto\
    \ &k, const auto &v) requires (hasKey && hasValue) {\n        left_merge(Treap(k,\
    \ v)); \n    }\n    struct Iterator {\n        using iterator_category = std::bidirectional_iterator_tag;\n\
    \        using difference_type   = std::ptrdiff_t;\n        using reference  \
    \       = const node&;\n        using value_type        = node;\n        using\
    \ pointer           = node*; \n        Iterator(node* ptr, const Treap *tree)\
    \ : m_ptr(ptr), m_tree(tree) {}\n        reference operator*() const { return\
    \ *m_ptr; }\n        auto operator->() const { return m_ptr; }\n        Iterator&\
    \ operator++() requires (!persistent) {\n            m_ptr = find_next(m_ptr);\n\
    \            return *this;\n        }\n        Iterator operator++(int) requires\
    \ (!persistent) {\n            Iterator tmp = *this;\n            ++(*this);\n\
    \            return tmp;\n        }\n        Iterator& operator--() requires (!persistent)\
    \ {\n            if (m_ptr == nullptr) m_ptr = m_tree->find_max();\n         \
    \   else m_ptr = find_prev(m_ptr);\n            return *this;\n        }\n   \
    \     Iterator operator--(int) requires (!persistent) {\n            Iterator\
    \ tmp = *this;\n            --(*this);\n            return tmp;\n        }\n \
    \       friend bool operator== (const Iterator& a, const Iterator& b) { return\
    \ a.m_ptr == b.m_ptr; };\n        friend bool operator!= (const Iterator& a, const\
    \ Iterator& b) { return a.m_ptr != b.m_ptr; };\n        void access_ptr() requires\
    \ (!persistent) {\n            access(m_ptr);\n        }\n    private:\n     \
    \   node* m_ptr;\n        const Treap* m_tree;\n    };\n    Iterator begin() const\
    \ { return Iterator(find_min(), this); }\n    Iterator end() const { return Iterator(nullptr,\
    \ this); }\n    Iterator rbegin() const { return Iterator(find_max(), this); }\n\
    \    Iterator bound_condition(const auto &condition) {\n        return Iterator(find(condition),\
    \ this);\n    }\n    Iterator bound_condition_value(const auto &condition) requires\
    \ (hasValue) {\n        return Iterator(find_value(condition), this);\n    }\n\
    \    template<typename K, typename Comp = std::less<Key>>\n    Iterator lower_bound(const\
    \ K &k, const Comp &cmp = Comp()) requires (hasKey) {\n        return Iterator(find([&k,\
    \ &cmp](node *src) { \n            return cmp(src->key, k);\n        }), this);\n\
    \    }\n    template<typename K, typename Comp = std::less<Key>>\n    Iterator\
    \ upper_bound(const K &k, const Comp &cmp = Comp()) requires (hasKey) {\n    \
    \    return Iterator(find([&k, &cmp](node *src) { \n            return !cmp(k,\
    \ src->key);\n        }), this);\n    }\n    template<typename V, typename Comp\
    \ = std::less<Value>>\n    Iterator lower_bound_value(const V &v, const Comp &cmp\
    \ = Comp()) requires (hasValue) {\n        return Iterator(find_value([&v, &cmp](const\
    \ Value &src) { \n            return cmp(src, v);\n        }), this);\n    }\n\
    \    template<typename V, typename Comp = std::less<Value>>\n    Iterator upper_bound_value(const\
    \ V &v, const Comp &cmp = Comp()) requires (hasValue) {\n        return Iterator(find_value([&v,\
    \ &cmp](const Value &src) { \n            return !cmp(v, src);\n        }), this);\n\
    \    }\n    template<bool try_access = true>\n    void erase(Iterator it) requires\
    \ (!persistent) {\n        if constexpr (try_access)\n            access(it);\n\
    \        node *target = it.operator->();\n        node *parent = target->f;\n\
    \        node *&point_to = !parent ? root : parent->l == target ? parent->l :\
    \ parent->r;\n        point_to = merge(target->l, target->r);\n        while (parent)\
    \ {\n            node *grand = parent->f;\n            parent->up();\n       \
    \     parent = grand;\n        }\n        NodeAlloc::deallocate(target);\n   \
    \ }\n    Treap split_key(const auto &condition) {\n        node *left;\n     \
    \   split(root, left, root, condition);\n        return Treap(left);\n    }\n\
    \    template<typename K, typename Comp = std::less<Key>>\n    Treap split_key_lt(const\
    \ K &k, const Comp &cmp = Comp()) requires (hasKey) {\n        return split_key([&k,\
    \ &cmp](node *src) {\n            return cmp(src->key, k); \n        });\n   \
    \ }\n    template<typename K, typename Comp = std::less<Key>>\n    Treap split_key_leq(const\
    \ K &k, const Comp &cmp = Comp()) requires (hasKey) {\n        return split_key([&k,\
    \ &cmp](node *src) {\n            return !cmp(k, src->key); \n        });\n  \
    \  }\n    Treap split_value(const auto &condition) requires (hasValue) {\n   \
    \     node *left;\n        split_value(root, left, root, Value(), condition);\n\
    \        return Treap(left);\n    }\n    Treap split_size(const int &k) requires\
    \ (hasSize) {\n        return split_value([&k](const Value &src) {\n         \
    \   return src.size() <= k;  \n        });\n    }\n    Key get_key() requires\
    \ (hasKey) {\n        return get_key(root);\n    }\n    Value product() const\
    \ requires (hasValue) {\n        return get_val(root);\n    }\n    template<typename\
    \ K, typename Comp = std::less<Key>>\n    Value prefix_product_key_lt(const K\
    \ &k, const Comp &cmp = Comp()) requires (hasKey && hasValue) {\n        return\
    \ prefix_product(root, [&k, &cmp](node *src) {\n            return cmp(src->key,\
    \ k);\n        });\n    }\n    template<typename K, typename Comp = std::less<Key>>\n\
    \    Value prefix_product_key_leq(const K &k, const Comp &cmp = Comp()) requires\
    \ (hasKey && hasValue) {\n        return prefix_product(root, [&k, &cmp](node\
    \ *src) {\n            return !cmp(k, src->key);\n        });\n    }\n    Value\
    \ prefix_product_cond(const auto &condition) const requires (hasValue) {\n   \
    \     return prefix_product_cond(root, Value(), condition);\n    }\n    std::array<Treap,\
    \ 2> split_range(int l, int r) requires (hasSize) {\n        assert(l <= r);\n\
    \        Treap left = split_size(l);\n        Treap right = split_size(r - l);\n\
    \        swap(right);\n        return {std::move(left), std::move(right)};\n \
    \   }\n    Value range_prod(int l, int r) requires (hasValue && hasSize) {\n \
    \       auto [left, right] = split_range(l, r);\n        Value res = product();\n\
    \        this->left_merge(left).right_merge(right);\n        return res;\n   \
    \ }\n    void range_transform(int l, int r, const auto &tag) requires (hasTag\
    \ && hasSize) {\n        auto [left, right] = split_range(l, r);\n        if (!empty())\
    \ transform(tag);\n        this->left_merge(left).right_merge(right);\n    }\n\
    \    void range_reverse(int l, int r) requires (Rev && hasSize) {\n        auto\
    \ [left, right] = split_range(l, r);\n        if (!empty()) reverse();\n     \
    \   this->left_merge(left).right_merge(right);\n    }\n    Iterator kth(int k)\
    \ requires (hasSize) {\n        return Iterator(find_value([&k](const Value &v)\
    \ {\n            return v.size() <= k;\n        }), this);\n    }\n};\n#line 5\
    \ \"test/0_custom/persistent-sequence/persistent-sequence.test.cpp\"\n\nstruct\
    \ Tag {\n    long long a = 1, b = 0;\n\n    Tag& operator+=(const Tag &rhs) {\n\
    \        b = rhs.a * b + rhs.b;\n        a *= rhs.a;\n        return *this;\n\
    \    }\n    bool operator==(const Tag&) const = default;\n};\n\nstruct Value {\n\
    \    int sz = 0;\n    long long sum = 0, weighted = 0;\n\n    int size() const\
    \ { return sz; }\n    Value operator+(const Value &rhs) const {\n        return\
    \ {sz + rhs.sz, sum + rhs.sum, weighted + rhs.weighted + sz * rhs.sum};\n    }\n\
    \    Value& operator+=(const Tag &tag) {\n        sum = tag.a * sum + tag.b *\
    \ sz;\n        weighted = tag.a * weighted + tag.b * sz * (sz + 1) / 2;\n    \
    \    return *this;\n    }\n    void reverse() {\n        weighted = (sz + 1) *\
    \ sum - weighted;\n    }\n};\n\nusing Tree = Treap<void, Value, Tag, true, DefaultAllocator,\
    \ true, true>;\n\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \n    int q;\n    std::cin >> q;\n    std::vector<Tree> versions(q + 1);\n   \
    \ for (int i = 1; i <= q; ++i) {\n        int v, l;\n        std::string op;\n\
    \        std::cin >> v >> op >> l;\n        auto &tree = versions[i];\n      \
    \  tree = versions[v];\n        if (op == \"INS\") {\n            int x;\n   \
    \         std::cin >> x;\n            auto left = tree.split_size(l);\n      \
    \      left.push_back(Value{1, x, x});\n            tree.left_merge(left);\n \
    \       }\n        else if (op == \"DEL\") {\n            auto left = tree.split_size(l);\n\
    \            tree.split_size(1);\n            tree.left_merge(left);\n       \
    \ }\n        else {\n            int r;\n            std::cin >> r;\n        \
    \    if (op == \"REV\") {\n                tree.range_reverse(l, r);\n       \
    \     }\n            else if (op == \"REFLECT\") {\n                int b;\n \
    \               std::cin >> b;\n                tree.range_transform(l, r, Tag{-1,\
    \ b});\n            }\n            else {\n                auto value = tree.range_prod(l,\
    \ r);\n                std::cout << value.sum << ' ' << value.weighted << '\\\
    n';\n            }\n        }\n    }\n}\n"
  code: "#define PROBLEM \"persistent-sequence\"\n#include \"assumption.hpp\"\n\n\
    #include \"DataStructure/Treap.hpp\"\n\nstruct Tag {\n    long long a = 1, b =\
    \ 0;\n\n    Tag& operator+=(const Tag &rhs) {\n        b = rhs.a * b + rhs.b;\n\
    \        a *= rhs.a;\n        return *this;\n    }\n    bool operator==(const\
    \ Tag&) const = default;\n};\n\nstruct Value {\n    int sz = 0;\n    long long\
    \ sum = 0, weighted = 0;\n\n    int size() const { return sz; }\n    Value operator+(const\
    \ Value &rhs) const {\n        return {sz + rhs.sz, sum + rhs.sum, weighted +\
    \ rhs.weighted + sz * rhs.sum};\n    }\n    Value& operator+=(const Tag &tag)\
    \ {\n        sum = tag.a * sum + tag.b * sz;\n        weighted = tag.a * weighted\
    \ + tag.b * sz * (sz + 1) / 2;\n        return *this;\n    }\n    void reverse()\
    \ {\n        weighted = (sz + 1) * sum - weighted;\n    }\n};\n\nusing Tree =\
    \ Treap<void, Value, Tag, true, DefaultAllocator, true, true>;\n\nint main() {\n\
    \    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\n    int\
    \ q;\n    std::cin >> q;\n    std::vector<Tree> versions(q + 1);\n    for (int\
    \ i = 1; i <= q; ++i) {\n        int v, l;\n        std::string op;\n        std::cin\
    \ >> v >> op >> l;\n        auto &tree = versions[i];\n        tree = versions[v];\n\
    \        if (op == \"INS\") {\n            int x;\n            std::cin >> x;\n\
    \            auto left = tree.split_size(l);\n            left.push_back(Value{1,\
    \ x, x});\n            tree.left_merge(left);\n        }\n        else if (op\
    \ == \"DEL\") {\n            auto left = tree.split_size(l);\n            tree.split_size(1);\n\
    \            tree.left_merge(left);\n        }\n        else {\n            int\
    \ r;\n            std::cin >> r;\n            if (op == \"REV\") {\n         \
    \       tree.range_reverse(l, r);\n            }\n            else if (op == \"\
    REFLECT\") {\n                int b;\n                std::cin >> b;\n       \
    \         tree.range_transform(l, r, Tag{-1, b});\n            }\n           \
    \ else {\n                auto value = tree.range_prod(l, r);\n              \
    \  std::cout << value.sum << ' ' << value.weighted << '\\n';\n            }\n\
    \        }\n    }\n}\n"
  dependsOn:
  - assumption.hpp
  - DataStructure/Treap.hpp
  - DataStructure/DefaultAllocator.hpp
  - Algebra/ValidOperation.hpp
  - Algebra/size_value.hpp
  isVerificationFile: true
  path: test/0_custom/persistent-sequence/persistent-sequence.test.cpp
  requiredBy: []
  timestamp: '2027-01-02 02:55:55+08:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: test/0_custom/persistent-sequence/persistent-sequence.test.cpp
layout: document
redirect_from:
- /verify/test/0_custom/persistent-sequence/persistent-sequence.test.cpp
- /verify/test/0_custom/persistent-sequence/persistent-sequence.test.cpp.html
title: test/0_custom/persistent-sequence/persistent-sequence.test.cpp
---
