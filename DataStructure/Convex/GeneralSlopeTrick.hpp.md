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
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/0_custom/GeneralSlopeTrick.test.cpp
    title: test/0_custom/GeneralSlopeTrick.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"DataStructure/Convex/GeneralSlopeTrick.hpp\"\n\n#line 2\
    \ \"DataStructure/Treap.hpp\"\n\n#line 2 \"DataStructure/DefaultAllocator.hpp\"\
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
    \ {\n            return v.size() <= k;\n        }), this);\n    }\n};\n#line 4\
    \ \"DataStructure/Convex/GeneralSlopeTrick.hpp\"\n\ntemplate<typename T = long\
    \ long, typename Sum = __int128,\n         template<typename> class Allocator\
    \ = DefaultAllocator, bool persistent = false>\nclass GeneralSlopeTrick {\n  \
    \  static_assert(std::numeric_limits<T>::is_signed && std::numeric_limits<T>::is_integer);\n\
    \    static_assert(std::numeric_limits<Sum>::is_signed && std::numeric_limits<Sum>::is_integer);\n\
    \n    // A monotone path in (x, p), where p is a subgradient. Area is measured\n\
    \    // relative to the initial slope. Persistent Treap merges use the node count.\n\
    \    struct Value {\n        T dx = 0, dp = 0;\n        Sum area = 0;\n      \
    \  int cnt = 0;\n        int size() const { return cnt; }\n        Value operator+(const\
    \ Value &v) const {\n            return {T(dx + v.dx), T(dp + v.dp), area + v.area\
    \ + Sum(dp) * v.dx, cnt + v.cnt};\n        }\n    };\n    using Tree = Treap<void,\
    \ Value, void, false, Allocator, persistent, true>;\n    Tree tree;\n    T x =\
    \ 0, p = 0;\n    Sum y = 0; // f(x) at the start of the finite path\n    bool\
    \ dual = false, bounded_l = false, bounded_r = false;\n    enum class State {\
    \ normal, positive_inf, negative_inf };\n    State state = State::normal;\n\n\
    \    T width(const Value &v) const { return dual ? v.dp : v.dx; }\n    T height(const\
    \ Value &v) const { return dual ? v.dx : v.dp; }\n    Sum area(const Value &v)\
    \ const { return dual ? Sum(v.dx) * v.dp - v.area : v.area; }\n    Value step(T\
    \ dx, T dp) const {\n        return dual ? Value{dp, dx, 0, 1} : Value{dx, dp,\
    \ 0, 1};\n    }\n    T last_x() const { return x + width(tree.product()); }\n\
    \    T last_p() const { return p + height(tree.product()); }\n    bool unbounded(T\
    \ slope) const {\n        return (!bounded_l && slope < p) || (!bounded_r && slope\
    \ > last_p());\n    }\n    GeneralSlopeTrick& set_infinite(State s) {\n      \
    \  *this = GeneralSlopeTrick();\n        state = s;\n        return *this;\n \
    \   }\n    // Cut at a, leaving the right part in tree. Extract any vertical step\n\
    \    // at a separately, so repeated updates at one coordinate coalesce.\n   \
    \ std::pair<Tree, T> cut(T a) {\n        bool affine = tree.empty() && !bounded_l\
    \ && !bounded_r;\n        if (a < x || affine) {\n            if (!affine) tree.push_front(step(x\
    \ - a, 0));\n            y += Sum(p) * (Sum(a) - x);\n            x = a;\n   \
    \         return {Tree(), 0};\n        }\n        T r = last_x();\n        if\
    \ (r < a) {\n            tree.push_back(step(a - r, 0));\n            return {std::move(tree),\
    \ 0};\n        }\n        auto left = tree.split_value([&](const Value &v) { return\
    \ width(v) < a - x; });\n        T need = a - x - width(left.product());\n   \
    \     if (need > 0) {\n            auto mid = tree.split_size(1);\n          \
    \  T len = width(mid.product());\n            assert(need <= len);\n         \
    \   if (need < len) {\n                left.push_back(step(need, 0));\n      \
    \          tree.push_front(step(len - need, 0));\n                return {std::move(left),\
    \ 0};\n            }\n            left.right_merge(mid);\n        }\n        auto\
    \ mid = tree.split_value([&](const Value &v) { return width(v) == 0; });\n   \
    \     T jump = height(mid.product());\n        return {std::move(left), jump};\n\
    \    }\n    // Add a two-piece function with slopes l and r, zero at a.\n    GeneralSlopeTrick&\
    \ add_hinge(T a, T l, T r) {\n        assert(l <= r);\n        if (state != State::normal\
    \ || l == r) return *this;\n        if (bounded_l && a <= x) return add_linear(r,\
    \ -Sum(r) * a);\n        if (bounded_r && a >= last_x()) return add_linear(l,\
    \ -Sum(l) * a);\n        auto [left, jump] = cut(a);\n        left.push_back(step(0,\
    \ jump + (r - l)));\n        tree.left_merge(left);\n        return add_linear(l,\
    \ -Sum(l) * a);\n    }\n    GeneralSlopeTrick& restrict_at(T a, bool keep_left)\
    \ {\n        if (empty()) return *this;\n        T r = last_x();\n        if (keep_left\
    \ ? bounded_r && a >= r : bounded_l && a <= x) return *this;\n        if (keep_left\
    \ ? bounded_l && a < x : bounded_r && a > r)\n            return set_infinite(State::positive_inf);\n\
    \        auto [left, jump] = cut(a);\n        if (keep_left) {\n            bounded_r\
    \ = true;\n            tree.swap(left);\n        }\n        else {\n         \
    \   Value v = left.product();\n            y += Sum(p) * width(v) + area(v);\n\
    \            x = a;\n            p += height(v) + jump;\n            bounded_l\
    \ = true;\n        }\n        return *this;\n    }\n\npublic:\n    static constexpr\
    \ T X_INF = std::numeric_limits<T>::max() / 2;\n    static constexpr Sum INF =\
    \ std::numeric_limits<Sum>::max() / 2;\n\n    GeneralSlopeTrick() = default;\n\
    \    static GeneralSlopeTrick point(T a = 0, Sum value = 0) {\n        GeneralSlopeTrick\
    \ f;\n        f.x = a;\n        f.y = value;\n        f.bounded_l = f.bounded_r\
    \ = true;\n        return f;\n    }\n    static GeneralSlopeTrick interval(T l,\
    \ T r, Sum value = 0) {\n        auto f = point(l, value);\n        if (l > r)\
    \ f.state = State::positive_inf;\n        if (l < r) f.tree.push_back(f.step(r\
    \ - l, 0));\n        return f;\n    }\n    bool empty() const { return state ==\
    \ State::positive_inf; }\n    std::pair<T, T> domain() const {\n        if (empty())\
    \ return {X_INF, -X_INF};\n        return {bounded_l ? x : -X_INF, bounded_r ?\
    \ last_x() : X_INF};\n    }\n    Sum eval(T a = 0) const {\n        if (empty()\
    \ || (bounded_l && a < x) || (bounded_r && a > last_x())) return INF;\n      \
    \  if (state == State::negative_inf) return -INF;\n        Value v = tree.prefix_product_cond([&](const\
    \ Value &v) { return x + width(v) <= a; });\n        Sum d = Sum(a) - x;\n   \
    \     return y + d * p + area(v) + (d - width(v)) * height(v);\n    }\n    //\
    \ Minimum of f(x) - slope * x. The optimum is at the crossing of p = slope.\n\
    \    Sum min_val(T slope = 0) const {\n        if (empty()) return INF;\n    \
    \    if (state == State::negative_inf || unbounded(slope)) return -INF;\n    \
    \    Value v = tree.prefix_product_cond([&](const Value &v) { return p + height(v)\
    \ < slope; });\n        return y + area(v) + Sum(p) * width(v) - Sum(slope) *\
    \ (x + width(v));\n    }\n    Sum top() const { return min_val(); }\n    std::pair<T,\
    \ T> top_interval(T slope = 0) const {\n        if (state != State::normal ||\
    \ unbounded(slope)) return {X_INF, -X_INF};\n        Value l = tree.prefix_product_cond([&](const\
    \ Value &v) { return p + height(v) < slope; });\n        Value r = tree.prefix_product_cond([&](const\
    \ Value &v) { return p + height(v) <= slope; });\n        return {!bounded_l &&\
    \ slope == p ? -X_INF : x + width(l),\n                !bounded_r && slope ==\
    \ last_p() ? X_INF : x + width(r)};\n    }\n\n    GeneralSlopeTrick& add_const(Sum\
    \ b) {\n        if (state == State::normal) y += b;\n        return *this;\n \
    \   }\n    GeneralSlopeTrick& add_linear(T a, Sum b = 0) {\n        if (state\
    \ == State::normal) {\n            p += a;\n            y += Sum(a) * x + b;\n\
    \        }\n        return *this;\n    }\n    GeneralSlopeTrick& shift(T a) {\n\
    \        if (!empty()) x += a;\n        return *this;\n    }\n    GeneralSlopeTrick&\
    \ add_x_minus_a(T a, T w = 1) { return add_hinge(a, 0, w); }\n    GeneralSlopeTrick&\
    \ add_a_minus_x(T a, T w = 1) { return add_hinge(a, -w, 0); }\n    GeneralSlopeTrick&\
    \ add_abs(T a, T w = 1) { return add_hinge(a, -w, w); }\n    GeneralSlopeTrick&\
    \ conjugate() {\n        if (empty()) return set_infinite(State::negative_inf);\n\
    \        if (state == State::negative_inf) return set_infinite(State::positive_inf);\n\
    \        y = Sum(x) * p - y;\n        std::swap(x, p);\n        dual = !dual;\n\
    \        bounded_l = !bounded_l;\n        bounded_r = !bounded_r;\n        return\
    \ *this;\n    }\n    GeneralSlopeTrick& restrict_left(T l) { return restrict_at(l,\
    \ false); }\n    GeneralSlopeTrick& restrict_right(T r) { return restrict_at(r,\
    \ true); }\n    GeneralSlopeTrick& restrict_domain(T l, T r) { return restrict_left(l).restrict_right(r);\
    \ }\n\n    // Add the smaller path as an affine function plus its slope jumps.\n\
    \    GeneralSlopeTrick& operator+=(GeneralSlopeTrick g) {\n        if (empty()\
    \ || g.empty()) return set_infinite(State::positive_inf);\n        if (g.state\
    \ == State::negative_inf || (state == State::normal && tree.size() < g.tree.size()))\n\
    \            std::swap(*this, g);\n        if (g.bounded_l) restrict_left(g.x);\n\
    \        if (g.bounded_r) restrict_right(g.last_x());\n        if (state != State::normal)\
    \ return *this;\n        add_linear(g.p, g.y - Sum(g.p) * g.x);\n        T a =\
    \ g.x;\n        for (int i = 0; i < g.tree.size(); ++i) {\n            const Value\
    \ &v = g.tree.kth(i)->org;\n            a += g.width(v);\n            if (T w\
    \ = g.height(v)) add_x_minus_a(a, w);\n        }\n        return *this;\n    }\n\
    \    GeneralSlopeTrick& convolve(GeneralSlopeTrick g) {\n        if (empty() ||\
    \ g.empty()) return set_infinite(State::positive_inf);\n        if (state == State::negative_inf\
    \ || g.state == State::negative_inf) {\n            // The value is -infinity\
    \ on the sum of the two domains.\n            bool lo = bounded_l && g.bounded_l,\
    \ hi = bounded_r && g.bounded_r;\n            T l = lo ? x + g.x : 0, r = hi ?\
    \ last_x() + g.last_x() : 0;\n            set_infinite(State::negative_inf);\n\
    \            if (lo) restrict_left(l);\n            if (hi) restrict_right(r);\n\
    \            return *this;\n        }\n        g.conjugate();\n        conjugate()\
    \ += std::move(g);\n        return conjugate();\n    }\n    GeneralSlopeTrick&\
    \ sliding_window_minimum(T a, T b) {\n        assert(a <= b);\n        return\
    \ a == b ? shift(a) : convolve(interval(a, b));\n    }\n    GeneralSlopeTrick&\
    \ prefix_min() { return convolve(GeneralSlopeTrick().restrict_left(0)); }\n  \
    \  GeneralSlopeTrick& suffix_min() { return convolve(GeneralSlopeTrick().restrict_right(0));\
    \ }\n};\n"
  code: "#pragma once\n\n#include \"DataStructure/Treap.hpp\"\n\ntemplate<typename\
    \ T = long long, typename Sum = __int128,\n         template<typename> class Allocator\
    \ = DefaultAllocator, bool persistent = false>\nclass GeneralSlopeTrick {\n  \
    \  static_assert(std::numeric_limits<T>::is_signed && std::numeric_limits<T>::is_integer);\n\
    \    static_assert(std::numeric_limits<Sum>::is_signed && std::numeric_limits<Sum>::is_integer);\n\
    \n    // A monotone path in (x, p), where p is a subgradient. Area is measured\n\
    \    // relative to the initial slope. Persistent Treap merges use the node count.\n\
    \    struct Value {\n        T dx = 0, dp = 0;\n        Sum area = 0;\n      \
    \  int cnt = 0;\n        int size() const { return cnt; }\n        Value operator+(const\
    \ Value &v) const {\n            return {T(dx + v.dx), T(dp + v.dp), area + v.area\
    \ + Sum(dp) * v.dx, cnt + v.cnt};\n        }\n    };\n    using Tree = Treap<void,\
    \ Value, void, false, Allocator, persistent, true>;\n    Tree tree;\n    T x =\
    \ 0, p = 0;\n    Sum y = 0; // f(x) at the start of the finite path\n    bool\
    \ dual = false, bounded_l = false, bounded_r = false;\n    enum class State {\
    \ normal, positive_inf, negative_inf };\n    State state = State::normal;\n\n\
    \    T width(const Value &v) const { return dual ? v.dp : v.dx; }\n    T height(const\
    \ Value &v) const { return dual ? v.dx : v.dp; }\n    Sum area(const Value &v)\
    \ const { return dual ? Sum(v.dx) * v.dp - v.area : v.area; }\n    Value step(T\
    \ dx, T dp) const {\n        return dual ? Value{dp, dx, 0, 1} : Value{dx, dp,\
    \ 0, 1};\n    }\n    T last_x() const { return x + width(tree.product()); }\n\
    \    T last_p() const { return p + height(tree.product()); }\n    bool unbounded(T\
    \ slope) const {\n        return (!bounded_l && slope < p) || (!bounded_r && slope\
    \ > last_p());\n    }\n    GeneralSlopeTrick& set_infinite(State s) {\n      \
    \  *this = GeneralSlopeTrick();\n        state = s;\n        return *this;\n \
    \   }\n    // Cut at a, leaving the right part in tree. Extract any vertical step\n\
    \    // at a separately, so repeated updates at one coordinate coalesce.\n   \
    \ std::pair<Tree, T> cut(T a) {\n        bool affine = tree.empty() && !bounded_l\
    \ && !bounded_r;\n        if (a < x || affine) {\n            if (!affine) tree.push_front(step(x\
    \ - a, 0));\n            y += Sum(p) * (Sum(a) - x);\n            x = a;\n   \
    \         return {Tree(), 0};\n        }\n        T r = last_x();\n        if\
    \ (r < a) {\n            tree.push_back(step(a - r, 0));\n            return {std::move(tree),\
    \ 0};\n        }\n        auto left = tree.split_value([&](const Value &v) { return\
    \ width(v) < a - x; });\n        T need = a - x - width(left.product());\n   \
    \     if (need > 0) {\n            auto mid = tree.split_size(1);\n          \
    \  T len = width(mid.product());\n            assert(need <= len);\n         \
    \   if (need < len) {\n                left.push_back(step(need, 0));\n      \
    \          tree.push_front(step(len - need, 0));\n                return {std::move(left),\
    \ 0};\n            }\n            left.right_merge(mid);\n        }\n        auto\
    \ mid = tree.split_value([&](const Value &v) { return width(v) == 0; });\n   \
    \     T jump = height(mid.product());\n        return {std::move(left), jump};\n\
    \    }\n    // Add a two-piece function with slopes l and r, zero at a.\n    GeneralSlopeTrick&\
    \ add_hinge(T a, T l, T r) {\n        assert(l <= r);\n        if (state != State::normal\
    \ || l == r) return *this;\n        if (bounded_l && a <= x) return add_linear(r,\
    \ -Sum(r) * a);\n        if (bounded_r && a >= last_x()) return add_linear(l,\
    \ -Sum(l) * a);\n        auto [left, jump] = cut(a);\n        left.push_back(step(0,\
    \ jump + (r - l)));\n        tree.left_merge(left);\n        return add_linear(l,\
    \ -Sum(l) * a);\n    }\n    GeneralSlopeTrick& restrict_at(T a, bool keep_left)\
    \ {\n        if (empty()) return *this;\n        T r = last_x();\n        if (keep_left\
    \ ? bounded_r && a >= r : bounded_l && a <= x) return *this;\n        if (keep_left\
    \ ? bounded_l && a < x : bounded_r && a > r)\n            return set_infinite(State::positive_inf);\n\
    \        auto [left, jump] = cut(a);\n        if (keep_left) {\n            bounded_r\
    \ = true;\n            tree.swap(left);\n        }\n        else {\n         \
    \   Value v = left.product();\n            y += Sum(p) * width(v) + area(v);\n\
    \            x = a;\n            p += height(v) + jump;\n            bounded_l\
    \ = true;\n        }\n        return *this;\n    }\n\npublic:\n    static constexpr\
    \ T X_INF = std::numeric_limits<T>::max() / 2;\n    static constexpr Sum INF =\
    \ std::numeric_limits<Sum>::max() / 2;\n\n    GeneralSlopeTrick() = default;\n\
    \    static GeneralSlopeTrick point(T a = 0, Sum value = 0) {\n        GeneralSlopeTrick\
    \ f;\n        f.x = a;\n        f.y = value;\n        f.bounded_l = f.bounded_r\
    \ = true;\n        return f;\n    }\n    static GeneralSlopeTrick interval(T l,\
    \ T r, Sum value = 0) {\n        auto f = point(l, value);\n        if (l > r)\
    \ f.state = State::positive_inf;\n        if (l < r) f.tree.push_back(f.step(r\
    \ - l, 0));\n        return f;\n    }\n    bool empty() const { return state ==\
    \ State::positive_inf; }\n    std::pair<T, T> domain() const {\n        if (empty())\
    \ return {X_INF, -X_INF};\n        return {bounded_l ? x : -X_INF, bounded_r ?\
    \ last_x() : X_INF};\n    }\n    Sum eval(T a = 0) const {\n        if (empty()\
    \ || (bounded_l && a < x) || (bounded_r && a > last_x())) return INF;\n      \
    \  if (state == State::negative_inf) return -INF;\n        Value v = tree.prefix_product_cond([&](const\
    \ Value &v) { return x + width(v) <= a; });\n        Sum d = Sum(a) - x;\n   \
    \     return y + d * p + area(v) + (d - width(v)) * height(v);\n    }\n    //\
    \ Minimum of f(x) - slope * x. The optimum is at the crossing of p = slope.\n\
    \    Sum min_val(T slope = 0) const {\n        if (empty()) return INF;\n    \
    \    if (state == State::negative_inf || unbounded(slope)) return -INF;\n    \
    \    Value v = tree.prefix_product_cond([&](const Value &v) { return p + height(v)\
    \ < slope; });\n        return y + area(v) + Sum(p) * width(v) - Sum(slope) *\
    \ (x + width(v));\n    }\n    Sum top() const { return min_val(); }\n    std::pair<T,\
    \ T> top_interval(T slope = 0) const {\n        if (state != State::normal ||\
    \ unbounded(slope)) return {X_INF, -X_INF};\n        Value l = tree.prefix_product_cond([&](const\
    \ Value &v) { return p + height(v) < slope; });\n        Value r = tree.prefix_product_cond([&](const\
    \ Value &v) { return p + height(v) <= slope; });\n        return {!bounded_l &&\
    \ slope == p ? -X_INF : x + width(l),\n                !bounded_r && slope ==\
    \ last_p() ? X_INF : x + width(r)};\n    }\n\n    GeneralSlopeTrick& add_const(Sum\
    \ b) {\n        if (state == State::normal) y += b;\n        return *this;\n \
    \   }\n    GeneralSlopeTrick& add_linear(T a, Sum b = 0) {\n        if (state\
    \ == State::normal) {\n            p += a;\n            y += Sum(a) * x + b;\n\
    \        }\n        return *this;\n    }\n    GeneralSlopeTrick& shift(T a) {\n\
    \        if (!empty()) x += a;\n        return *this;\n    }\n    GeneralSlopeTrick&\
    \ add_x_minus_a(T a, T w = 1) { return add_hinge(a, 0, w); }\n    GeneralSlopeTrick&\
    \ add_a_minus_x(T a, T w = 1) { return add_hinge(a, -w, 0); }\n    GeneralSlopeTrick&\
    \ add_abs(T a, T w = 1) { return add_hinge(a, -w, w); }\n    GeneralSlopeTrick&\
    \ conjugate() {\n        if (empty()) return set_infinite(State::negative_inf);\n\
    \        if (state == State::negative_inf) return set_infinite(State::positive_inf);\n\
    \        y = Sum(x) * p - y;\n        std::swap(x, p);\n        dual = !dual;\n\
    \        bounded_l = !bounded_l;\n        bounded_r = !bounded_r;\n        return\
    \ *this;\n    }\n    GeneralSlopeTrick& restrict_left(T l) { return restrict_at(l,\
    \ false); }\n    GeneralSlopeTrick& restrict_right(T r) { return restrict_at(r,\
    \ true); }\n    GeneralSlopeTrick& restrict_domain(T l, T r) { return restrict_left(l).restrict_right(r);\
    \ }\n\n    // Add the smaller path as an affine function plus its slope jumps.\n\
    \    GeneralSlopeTrick& operator+=(GeneralSlopeTrick g) {\n        if (empty()\
    \ || g.empty()) return set_infinite(State::positive_inf);\n        if (g.state\
    \ == State::negative_inf || (state == State::normal && tree.size() < g.tree.size()))\n\
    \            std::swap(*this, g);\n        if (g.bounded_l) restrict_left(g.x);\n\
    \        if (g.bounded_r) restrict_right(g.last_x());\n        if (state != State::normal)\
    \ return *this;\n        add_linear(g.p, g.y - Sum(g.p) * g.x);\n        T a =\
    \ g.x;\n        for (int i = 0; i < g.tree.size(); ++i) {\n            const Value\
    \ &v = g.tree.kth(i)->org;\n            a += g.width(v);\n            if (T w\
    \ = g.height(v)) add_x_minus_a(a, w);\n        }\n        return *this;\n    }\n\
    \    GeneralSlopeTrick& convolve(GeneralSlopeTrick g) {\n        if (empty() ||\
    \ g.empty()) return set_infinite(State::positive_inf);\n        if (state == State::negative_inf\
    \ || g.state == State::negative_inf) {\n            // The value is -infinity\
    \ on the sum of the two domains.\n            bool lo = bounded_l && g.bounded_l,\
    \ hi = bounded_r && g.bounded_r;\n            T l = lo ? x + g.x : 0, r = hi ?\
    \ last_x() + g.last_x() : 0;\n            set_infinite(State::negative_inf);\n\
    \            if (lo) restrict_left(l);\n            if (hi) restrict_right(r);\n\
    \            return *this;\n        }\n        g.conjugate();\n        conjugate()\
    \ += std::move(g);\n        return conjugate();\n    }\n    GeneralSlopeTrick&\
    \ sliding_window_minimum(T a, T b) {\n        assert(a <= b);\n        return\
    \ a == b ? shift(a) : convolve(interval(a, b));\n    }\n    GeneralSlopeTrick&\
    \ prefix_min() { return convolve(GeneralSlopeTrick().restrict_left(0)); }\n  \
    \  GeneralSlopeTrick& suffix_min() { return convolve(GeneralSlopeTrick().restrict_right(0));\
    \ }\n};\n"
  dependsOn:
  - DataStructure/Treap.hpp
  - DataStructure/DefaultAllocator.hpp
  - Algebra/ValidOperation.hpp
  - Algebra/size_value.hpp
  isVerificationFile: false
  path: DataStructure/Convex/GeneralSlopeTrick.hpp
  requiredBy: []
  timestamp: '2027-01-01 23:22:16+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/0_custom/GeneralSlopeTrick.test.cpp
documentation_of: DataStructure/Convex/GeneralSlopeTrick.hpp
layout: document
title: General Slope Trick
---

Maintains a convex piecewise linear function on a closed interval, a ray, or the whole real line. Breakpoints and slopes are integral. A point and the empty domain are also supported.

Use `GeneralSlopeTrick` for large weights, explicit domain constraints, convex conjugation, or branching versions. The heap-based `SlopeTrick` has a cheaper $O(1)$ minimum query for unit-weight updates.

## Usage

```cpp
using F = GeneralSlopeTrick<>;
auto f = F::point();                       // only x = 0 is feasible
f.sliding_window_minimum(-2, 4);           // zero on [-2, 4]
f.add_abs(1, 1000000000).add_linear(3);
assert(f.top() == 3 && f.eval(2) == 1000000006);
assert(f.top_interval() == std::pair(1LL, 1LL));
```

```cpp
template<typename T = long long, typename Sum = __int128,
         template<typename> class Allocator = DefaultAllocator, bool persistent = false>
class GeneralSlopeTrick;
```

Both numeric types must be signed integers. Coordinates, slopes, weights and total coordinate and slope spans must fit `T`. Costs, areas, products and intermediate sums must fit `Sum`. The number of stored steps must fit `int`. Choose `long long` for `Sum` when that range suffices.

## Versions

```cpp
using P = GeneralSlopeTrick<long long, __int128, DefaultAllocator, true>;
P base;
base.add_abs(2, 3);
auto left = base, right = base;
left.restrict_right(0);
right.shift(4);
assert(base.eval(2) == 0 && left.top() == 6 && right.eval(6) == 0);
```

Every update modifies its receiver and returns a reference to it. Copy a version before updating to retain the original. Any version can be used as the starting point for another branch.

* With `persistent = true`, copying takes $O(1)$ time and space. Nodes are shared until a path changes. A single hinge or domain cut allocates $O(\log n)$ nodes in expectation.
* With `persistent = false`, copying takes $O(n)$ time and space. Moving a version takes $O(1)$ in either mode.
* All queries are read-only and allocate no nodes. The tree releases nodes through `Allocator::deallocate` when their last reference disappears. Add $O(k)$ time to any operation that releases $k$ nodes, including a cut, assignment or destruction. `PoolAllocator` ignores deallocations.

Here $n$ is the number of stored horizontal and vertical steps. All logarithmic bounds are expected and use $\log(n+2)$. Weight magnitudes do not affect the number of steps.

## Construction and queries

| Method | Result | Time |
|---|---|---|
| `GeneralSlopeTrick()` | Zero everywhere | $O(1)$ |
| `point(a = 0, value = 0)` | Constant `value` at $a$ only | $O(1)$ |
| `interval(l, r, value = 0)` | Constant `value` for $l\le x\le r$, empty if $l>r$ | $O(1)$ |
| `empty()` | Whether the domain is empty | $O(1)$ |
| `domain()` | Closed domain endpoints as `std::pair<T, T>` | $O(1)$ |
| `eval(x = 0)` | $f(x)$ as `Sum` | $O(\log n)$ |
| `min_val(p = 0)` | $\inf_x (f(x)-px)$ as `Sum` | $O(\log n)$ |
| `top()` | Shorthand for `min_val(0)` | $O(\log n)$ |
| `top_interval(p = 0)` | Closed interval minimizing $f(x)-px$ | $O(\log n)$ |

`point` and `interval` are static factories. An unbounded endpoint is reported as `-X_INF` or `X_INF`. The empty interval is `{X_INF, -X_INF}`. Values outside the domain are `INF`. An empty function has minimum `INF`. If the infimum is $-\infty$, `min_val` returns `-INF`. In either infinite case `top_interval` returns the empty interval.

`X_INF` and `INF` are half the maximum of `T` and `Sum` respectively. They are output markers. Keep finite outputs strictly between the corresponding markers to distinguish them from infinity. The tree stores finite steps only.

## Updates

| Method | New function or domain | Time |
|---|---|---|
| `add_const(b)` | $f(x)+b$ | $O(1)$ |
| `add_linear(a, b = 0)` | $f(x)+ax+b$ | $O(1)$ |
| `shift(a)` | $f(x-a)$ | $O(1)$ |
| `conjugate()` | $f^{\ast}(p)=\sup_x(px-f(x))$ | $O(1)$ |
| `add_x_minus_a(a, w = 1)` | $f(x)+w\max(0,x-a)$ | $O(\log n)$ |
| `add_a_minus_x(a, w = 1)` | $f(x)+w\max(0,a-x)$ | $O(\log n)$ |
| `add_abs(a, w = 1)` | $f(x)+w\lvert x-a\rvert$ | $O(\log n)$ |
| `restrict_left(l)` | Keep $x\ge l$ | $O(\log n)$ |
| `restrict_right(r)` | Keep $x\le r$ | $O(\log n)$ |
| `restrict_domain(l, r)` | Keep $l\le x\le r$ | $O(\log n)$ |
| `sliding_window_minimum(a, b)` | $\inf_{a\le t\le b} f(x-t)$ | $O(\log n)$ |
| `prefix_min()` | $\inf_{t\le x} f(t)$ | $O(\log n)$ |
| `suffix_min()` | $\inf_{t\ge x} f(t)$ | $O(\log n)$ |

The hinge methods take the center first and require $w\ge 0$. A sliding window requires $a\le b$.

### Combining functions

```cpp
f += g;                     // pointwise sum
f.convolve(std::move(g));   // infimal convolution, consuming g
```

Pointwise addition intersects the domains. Infimal convolution computes $\inf_t (f(x-t)+g(t))$ on the sum of the domains. The first operation inserts slope jumps from the smaller tree into the larger tree. The second uses $(f^{\ast}+g^{\ast})^{\ast}$. A sliding window is convolution with a function equal to zero on the window and $+\infty$ elsewhere.

For step counts $m\le n$, either operation takes expected $O((m+1)\log(n+2))$ time, plus any copying and reclamation. Both take `g` by value. In nonpersistent mode, use `std::move(g)` if the caller can give up `g` to avoid a deep copy.

### Infinite values

A finite function can have infimum $-\infty$ and regain a finite minimum after an update. For instance, `f.add_linear(1)` starting from zero has no minimum, and `f.add_linear(-1)` restores the zero function. Taking `prefix_min()` on the increasing line instead gives $-\infty$ everywhere. Finite additions preserve this value on the remaining domain. Conjugating an empty function gives $-\infty$ everywhere. Conjugating a function taking $-\infty$ anywhere gives the empty function.

## Representation

An implicit Treap stores the monotone path of $(x,p)$ with $p\in\partial f(x)$. Horizontal steps follow a linear piece, vertical steps record a slope jump. Each subtree stores its horizontal span $d_x$, vertical span $d_p$, step count and signed area relative to the starting slope. Concatenating two paths gives

$$A_{12}=A_1+A_2+d_{p,1}d_{x,2}.$$

A prefix search by coordinate evaluates the function. A prefix search by slope finds a minimum of $f(x)-px$. Conjugation exchanges the axes, changes the starting value to $xp-f(x)$, and reads the area as $d_xd_p-A$. The tree itself is unchanged.
