#pragma once

#include "DataStructure/DefaultAllocator.hpp"
#include "Algebra/ValidOperation.hpp"
#include "Algebra/size_value.hpp"

#ifndef RNGSEED
    #define RNGSEED 880301
#endif

template<typename Key = void, 
         typename Value = size_v,
         typename Tag = void, 
         bool Rev = false,
         template<typename> class Allocator = DefaultAllocator,
         bool persistent = false,
         bool managed = false
>
class Treap {
    static constexpr bool hasKey = !std::is_void_v<Key>;
    static constexpr bool hasValue = !std::is_void_v<Value>;
    static constexpr bool hasTag = !std::is_void_v<Tag>;
    static constexpr bool hasTagToKey = AssignAddable<Key, Tag>;
    static constexpr bool hasTagToValue = AssignAddable<Value, Tag>;
    static constexpr bool usePri = !persistent;
    static constexpr bool hasSize = requires(Value v) { v.size(); };
    static constexpr bool hasValueReverse = requires(Value v) { v.reverse(); };
    struct Empty {};
    template <bool Condition, typename T>
    static auto get_default() {
        if constexpr (Condition) return T();
        else return Empty{};
    }
    template <bool Condition>
    static auto get_pri() {
        if constexpr (Condition) return rng();
        else return Empty{};
    }
    static_assert(hasKey || hasValue);
    static_assert(!hasValue || Addable<Value, Value>);
    static_assert(!hasTag || (AssignAddable<Tag, Tag> && (hasTagToKey || hasTagToValue)));
    static inline std::conditional_t<!persistent, std::mt19937, std::mt19937_64> rng{RNGSEED};
    struct node {
        node *l = nullptr, *r = nullptr;
        [[no_unique_address]] std::conditional_t<!persistent, node*, Empty> f = get_default<!persistent, node*>();
        [[no_unique_address]] std::conditional_t<hasKey, Key, Empty> key = get_default<hasKey, Key>();
        [[no_unique_address]] std::conditional_t<hasValue, Value, Empty> org = get_default<hasValue, Value>();
        [[no_unique_address]] std::conditional_t<hasValue, Value, Empty> val = get_default<hasValue, Value>();
        [[no_unique_address]] std::conditional_t<hasTag, Tag, Empty> lazy = get_default<hasTag, Tag>();
        [[no_unique_address]] std::conditional_t<Rev, int, Empty> rev = get_default<Rev, int>();
        [[no_unique_address]] std::conditional_t<usePri, unsigned, Empty> pri = get_pri<usePri>();
        [[no_unique_address]] std::conditional_t<managed && persistent, unsigned, Empty> extra{};
        void up() {
            if constexpr (hasValue) {
                val = org;
                if (l) val = l->val + org;
                if (r) val = val + r->val;
            }
            if constexpr (!persistent) {
                f = nullptr;
                if (l) l->f = this;
                if (r) r->f = this;
            }
        }
        void give_tag(const auto &tag) requires (hasTag) {
            if constexpr (hasTagToValue) {
                org += tag; 
                val += tag;
            }
            if constexpr (hasTagToKey) {
                key += tag;
            }
            lazy += tag;
        }
        void reverse() requires (Rev) {
            rev ^= 1;
            if constexpr (hasValueReverse) {
                org.reverse();
                val.reverse();
            }
            std::swap(l, r);
        }
        void down() requires (hasTag || Rev) {
            bool need_rev = false;
            if constexpr (Rev) need_rev = rev;
            bool need_tag = false;
            if constexpr (hasTag) { 
                if constexpr (std::equality_comparable<Tag>) need_tag = !(lazy == Tag());
                else need_tag = true;
            }
            if (!need_rev && !need_tag) return;
            if (l) {
                if constexpr (persistent) l = writable(l);
                if constexpr (hasTag) if (need_tag) l->give_tag(lazy);
                if constexpr (Rev) if (need_rev) l->reverse();
            }
            if (r) {
                if constexpr (persistent) r = writable(r);
                if constexpr (hasTag) if (need_tag) r->give_tag(lazy);
                if constexpr (Rev) if (need_rev) r->reverse();
            }
            if constexpr (hasTag) lazy = Tag();
            if constexpr (Rev) rev = 0;
        }
        node() = default;
        node(const auto &v) requires (!hasKey || !hasValue) {
            if constexpr (hasKey) key = Key(v);
            else org = val = Value(v);
        }
        node(const auto &k, const auto &v) requires (hasKey && hasValue) : key(k), org(v), val(v) {
        }
        friend std::ostream& operator<<(std::ostream& os, const node &v) {
            if constexpr (hasKey && hasValue) os << "{key = " << v.key << ", org = " << v.org << "}";
            else if constexpr (hasKey) os << v.key;
            else os << v.org;
            return os;
        }
        void debuginfo() const {
            std::cerr << "\e[1;33minfo: ";
            auto printnode = [&](std::string name, node* ptr) {
                std::cerr << name << ": ";
                if (ptr) std::cerr << *ptr;
                else std::cerr << "null";
            };
            printnode("l", l), std::cerr << ", ";
            printnode("r", r), std::cerr << ", ";
            if constexpr (!persistent) printnode("f", f);
            std::cerr << "\e[0m\n";
        }
    };
    using NodeAlloc = Allocator<node>;
    node *root = nullptr;
    static node *copy_tree(node *p, node *parent = nullptr) requires (managed) {
        if (!p) return nullptr;
        if constexpr (persistent) {
            ++p->extra;
            return p;
        }
        else {
            node *q = NodeAlloc::allocate(*p);
            q->l = copy_tree(p->l, q);
            q->r = copy_tree(p->r, q);
            q->f = parent;
            return q;
        }
    }
    static node *writable(node *p) requires (persistent) {
        if constexpr (!managed) return NodeAlloc::allocate(*p);
        else {
            if (!p->extra) return p;
            node *q = NodeAlloc::allocate(*p);
            --p->extra;
            q->extra = 0;
            q->l = copy_tree(p->l);
            q->r = copy_tree(p->r);
            return q;
        }
    }
    static void split(node *source, node *&left, node *&right, const auto &condition) {
        if (!source) return left = right = nullptr, void();
        if constexpr (persistent) source = writable(source);
        if constexpr (hasTag || Rev) source->down();
        if (condition(source)) {
            left = source;
            split(source->r, left->r, right, condition);
            left->up();
        }
        else {
            right = source;
            split(source->l, left, right->l, condition);
            right->up();
        }
    }
    static void split_value(node *source, node *&left, node *&right, const auto &left_product, const auto &condition) requires (hasValue) {
        if (!source) return left = right = nullptr, void();
        if constexpr (persistent) source = writable(source);
        if constexpr (hasTag || Rev) source->down();
        Value current = left_product + get_val(source->l) + source->org;
        if (condition(current)) {
            left = source;
            split_value(source->r, left->r, right, current, condition);
            left->up();
        }
        else {
            right = source;
            split_value(source->l, left, right->l, left_product, condition);
            right->up();
        }
    }
    static Value prefix_product(node *source, const auto &condition) requires (hasValue) {
        if (!source) return Value();
        if constexpr (hasTag || Rev) source->down();
        if (condition(source))
            return get_val(source->l) + source->org + prefix_product(source->r, condition);
        return prefix_product(source->l, condition);
    }
    static Value prefix_product_cond(node *source, const auto &left_product, const auto &condition) requires (hasValue) {
        if (!source) return left_product;
        if constexpr (hasTag || Rev) source->down();
        Value current = left_product + get_val(source->l) + source->org;
        if (condition(current))
            return prefix_product_cond(source->r, current, condition);
        return prefix_product_cond(source->l, left_product, condition);
    }
    static node *merge(node *left, node *right) {
        if (!left || !right) return left ? left : right;
        bool useleft = true;
        if constexpr (usePri)
            useleft = left->pri < right->pri;
        else
            useleft = rng() % (get_size(left) + get_size(right)) < get_size(left);
        if (useleft) {
            if constexpr (persistent) left = writable(left);
            if constexpr (hasTag || Rev) left->down();
            left->r = merge(left->r, right);
            left->up();
            return left;
        }
        if constexpr (persistent) right = writable(right);
        if constexpr (hasTag || Rev) right->down();
        right->l = merge(left, right->l);
        right->up();
        return right;
    }
    static Key get_key(node *a) requires (hasKey) {
        return get_key(a, Key());
    }
    static Key get_key(node *a, auto Default) requires (hasKey) {
        return a ? a->key : Default;
    }
    static Value get_org(node *a) requires (hasValue) {
        return a ? a->org : Value();
    }
    static Value get_org(node *a, auto Default) requires (hasValue) {
        return a ? a->org : Default;
    }
    static Value get_val(node *a) requires (hasValue) {
        return a ? a->val : Value();
    }
    static Value get_val(node *a, Value Default) requires (hasValue) {
        return a ? a->val : Default;
    }
    static size_t get_size(node *a) requires (hasSize) { 
        return a ? a->val.size() : 0;
    }
    static void free(node *&ptr) requires (!persistent || managed) {
        if (ptr == nullptr) return;
        if constexpr (persistent) {
            if (ptr->extra) {
                --ptr->extra;
                ptr = nullptr;
                return;
            }
        }
        free(ptr->l);
        free(ptr->r);
        NodeAlloc::deallocate(ptr);
        ptr = nullptr;
    }
    static node* find_min(node *start) {
        if (!start) return nullptr;
        node *res = start;
        while (true) {
            if constexpr (hasTag || Rev) res->down();
            if (res->l) res = res->l;
            else break;
        }
        return res;
    }
    node* find_min() const {
        return find_min(root);
    }
    static node* find_max(node *start) {
        if (!start) return nullptr;
        node *res = start;
        while (true) {
            if constexpr (hasTag || Rev) res->down();
            if (res->r) res = res->r;
            else break;
        }
        return res;
    }
    node* find_max() const {
        return find_max(root);
    }
    static void access(node *ptr) requires (!persistent) {
        assert(ptr != nullptr);
        if (ptr->f != nullptr)
            access(ptr->f);
        if constexpr (hasTag || Rev) ptr->down();
    }
    static node* find_next(node *ptr) requires (!persistent) {
        assert(ptr != nullptr);
        access(ptr);
        if (ptr->r != nullptr)
            return find_min(ptr->r);
        while (ptr->f != nullptr && ptr->f->r == ptr)
            ptr = ptr->f;
        if (ptr->f == nullptr) return nullptr;
        return ptr->f;
    }
    static node* find_prev(node *ptr) requires (!persistent) {
        assert(ptr != nullptr);
        access(ptr);
        if (ptr->l != nullptr)
            return find_max(ptr->l);
        while (ptr->f != nullptr && ptr->f->l == ptr)
            ptr = ptr->f;
        assert(ptr->f != nullptr);
        return ptr->f;
    }
    node *find(const auto &condition) {
        node *cur = root, *res = nullptr;
        while (cur != nullptr) {
            if constexpr (hasTag || Rev) cur->down();
            if (condition(cur))
                cur = cur->r;
            else {
                res = cur;
                cur = cur->l;
            }
        }
        return res;
    }
    node *find_value(const auto &condition) {
        node *cur = root, *res = nullptr;
        Value left_product = Value();
        while (cur != nullptr) {
            if constexpr (hasTag || Rev) cur->down();
            Value current = left_product + get_val(cur->l) + cur->org; 
            if (condition(current)) {
                cur = cur->r;
                left_product = current;
            }
            else {
                res = cur;
                cur = cur->l;
            }
        }
        return res;
    }
public:
    Treap() = default;
    Treap(const Treap&) requires (!managed) = default;
    Treap& operator=(const Treap&) requires (!managed) = default;
    ~Treap() requires (!managed) = default;
    Treap(const Treap &rhs) requires (managed) : root(copy_tree(rhs.root)) {}
    Treap(Treap &&rhs) noexcept requires (managed) : root(std::exchange(rhs.root, nullptr)) {}
    Treap& operator=(Treap rhs) requires (managed) {
        swap(rhs);
        return *this;
    }
    ~Treap() requires (managed) { free(root); }
    Treap(node *root_) : root(root_) {}
    Treap(const auto &v) requires (!hasKey || !hasValue) : root(NodeAlloc::allocate(v)) {}
    Treap(const auto &k, const auto &v) requires (hasKey && hasValue) : root(NodeAlloc::allocate(k, v)) {}
    void destruct() requires (!persistent) {
        free(root);
    }
    void reverse() requires (Rev) {
        if (root) {
            if constexpr (persistent) root = writable(root);
            root->reverse();
        }
    }
    void transform(const auto &tag) requires (hasTag) {
        if (root) {
            if constexpr (persistent) root = writable(root);
            root->give_tag(tag);
        }
    }
    Treap& left_merge(auto&& left) requires std::same_as<std::decay_t<decltype(left)>, Treap> {
        root = merge(left.root, root);
        left.root = nullptr;
        return *this;
    }
    Treap& right_merge(auto&& right) requires std::same_as<std::decay_t<decltype(right)>, Treap> {
        root = merge(root, right.root);
        right.root = nullptr;
        return *this;
    }
    static Treap merge(auto&& left, auto&& right) 
        requires (std::same_as<std::decay_t<decltype(left)>, Treap> &&
                  std::same_as<std::decay_t<decltype(right)>, Treap>) {
        Treap res(merge(left.root, right.root));
        left.root = right.root = nullptr;
        return res;
    }
    void swap(Treap &rhs) {
        std::swap(root, rhs.root);
    }
    bool empty() {
        return root == nullptr;
    }
    int size() requires (hasSize) {
        return get_size(root);
    }
    void push_back(const auto &v) {
        right_merge(Treap(v));
    }
    void push_back(const auto &k, const auto &v) requires (hasKey && hasValue) {
        right_merge(Treap(k, v));
    }
    void push_front(const auto &v) {
        left_merge(Treap(v)); 
    }
    void push_front(const auto &k, const auto &v) requires (hasKey && hasValue) {
        left_merge(Treap(k, v)); 
    }
    struct Iterator {
        using iterator_category = std::bidirectional_iterator_tag;
        using difference_type   = std::ptrdiff_t;
        using reference         = const node&;
        using value_type        = node;
        using pointer           = node*; 
        Iterator(node* ptr, const Treap *tree) : m_ptr(ptr), m_tree(tree) {}
        reference operator*() const { return *m_ptr; }
        auto operator->() const { return m_ptr; }
        Iterator& operator++() requires (!persistent) {
            m_ptr = find_next(m_ptr);
            return *this;
        }
        Iterator operator++(int) requires (!persistent) {
            Iterator tmp = *this;
            ++(*this);
            return tmp;
        }
        Iterator& operator--() requires (!persistent) {
            if (m_ptr == nullptr) m_ptr = m_tree->find_max();
            else m_ptr = find_prev(m_ptr);
            return *this;
        }
        Iterator operator--(int) requires (!persistent) {
            Iterator tmp = *this;
            --(*this);
            return tmp;
        }
        friend bool operator== (const Iterator& a, const Iterator& b) { return a.m_ptr == b.m_ptr; };
        friend bool operator!= (const Iterator& a, const Iterator& b) { return a.m_ptr != b.m_ptr; };
        void access_ptr() requires (!persistent) {
            access(m_ptr);
        }
    private:
        node* m_ptr;
        const Treap* m_tree;
    };
    Iterator begin() const { return Iterator(find_min(), this); }
    Iterator end() const { return Iterator(nullptr, this); }
    Iterator rbegin() const { return Iterator(find_max(), this); }
    Iterator bound_condition(const auto &condition) {
        return Iterator(find(condition), this);
    }
    Iterator bound_condition_value(const auto &condition) requires (hasValue) {
        return Iterator(find_value(condition), this);
    }
    template<typename K, typename Comp = std::less<Key>>
    Iterator lower_bound(const K &k, const Comp &cmp = Comp()) requires (hasKey) {
        return Iterator(find([&k, &cmp](node *src) { 
            return cmp(src->key, k);
        }), this);
    }
    template<typename K, typename Comp = std::less<Key>>
    Iterator upper_bound(const K &k, const Comp &cmp = Comp()) requires (hasKey) {
        return Iterator(find([&k, &cmp](node *src) { 
            return !cmp(k, src->key);
        }), this);
    }
    template<typename V, typename Comp = std::less<Value>>
    Iterator lower_bound_value(const V &v, const Comp &cmp = Comp()) requires (hasValue) {
        return Iterator(find_value([&v, &cmp](const Value &src) { 
            return cmp(src, v);
        }), this);
    }
    template<typename V, typename Comp = std::less<Value>>
    Iterator upper_bound_value(const V &v, const Comp &cmp = Comp()) requires (hasValue) {
        return Iterator(find_value([&v, &cmp](const Value &src) { 
            return !cmp(v, src);
        }), this);
    }
    template<bool try_access = true>
    void erase(Iterator it) requires (!persistent) {
        if constexpr (try_access)
            access(it);
        node *target = it.operator->();
        node *parent = target->f;
        node *&point_to = !parent ? root : parent->l == target ? parent->l : parent->r;
        point_to = merge(target->l, target->r);
        while (parent) {
            node *grand = parent->f;
            parent->up();
            parent = grand;
        }
        NodeAlloc::deallocate(target);
    }
    Treap split_key(const auto &condition) {
        node *left;
        split(root, left, root, condition);
        return Treap(left);
    }
    template<typename K, typename Comp = std::less<Key>>
    Treap split_key_lt(const K &k, const Comp &cmp = Comp()) requires (hasKey) {
        return split_key([&k, &cmp](node *src) {
            return cmp(src->key, k); 
        });
    }
    template<typename K, typename Comp = std::less<Key>>
    Treap split_key_leq(const K &k, const Comp &cmp = Comp()) requires (hasKey) {
        return split_key([&k, &cmp](node *src) {
            return !cmp(k, src->key); 
        });
    }
    Treap split_value(const auto &condition) requires (hasValue) {
        node *left;
        split_value(root, left, root, Value(), condition);
        return Treap(left);
    }
    Treap split_size(const int &k) requires (hasSize) {
        return split_value([&k](const Value &src) {
            return src.size() <= k;  
        });
    }
    Key get_key() requires (hasKey) {
        return get_key(root);
    }
    Value product() const requires (hasValue) {
        return get_val(root);
    }
    template<typename K, typename Comp = std::less<Key>>
    Value prefix_product_key_lt(const K &k, const Comp &cmp = Comp()) requires (hasKey && hasValue) {
        return prefix_product(root, [&k, &cmp](node *src) {
            return cmp(src->key, k);
        });
    }
    template<typename K, typename Comp = std::less<Key>>
    Value prefix_product_key_leq(const K &k, const Comp &cmp = Comp()) requires (hasKey && hasValue) {
        return prefix_product(root, [&k, &cmp](node *src) {
            return !cmp(k, src->key);
        });
    }
    Value prefix_product_cond(const auto &condition) const requires (hasValue) {
        return prefix_product_cond(root, Value(), condition);
    }
    std::array<Treap, 2> split_range(int l, int r) requires (hasSize) {
        assert(l <= r);
        Treap left = split_size(l);
        Treap right = split_size(r - l);
        swap(right);
        return {std::move(left), std::move(right)};
    }
    Value range_prod(int l, int r) requires (hasValue && hasSize) {
        auto [left, right] = split_range(l, r);
        Value res = product();
        this->left_merge(left).right_merge(right);
        return res;
    }
    void range_transform(int l, int r, const auto &tag) requires (hasTag && hasSize) {
        auto [left, right] = split_range(l, r);
        if (!empty()) transform(tag);
        this->left_merge(left).right_merge(right);
    }
    void range_reverse(int l, int r) requires (Rev && hasSize) {
        auto [left, right] = split_range(l, r);
        if (!empty()) reverse();
        this->left_merge(left).right_merge(right);
    }
    Iterator kth(int k) requires (hasSize) {
        return Iterator(find_value([&k](const Value &v) {
            return v.size() <= k;
        }), this);
    }
};
