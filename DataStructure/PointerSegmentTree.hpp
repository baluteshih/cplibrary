#pragma once

#include "DataStructure/DefaultAllocator.hpp"
#include "Algebra/ValidOperation.hpp"

template<typename Value = int, typename Tag = void, bool pushdown = true, template<typename> class Allocator = DefaultAllocator, bool dynamic = false, bool persistent = false, typename Index = int>
class PointerSegmentTree {
    static_assert(std::signed_integral<Index>);
    static constexpr bool hasTag = !std::is_same_v<Tag, void>;
    static constexpr bool hasGet = requires(Index l, Index r) { Value::get(l, r); };
    static_assert(pushdown || hasTag, "Lazy tag must exist when pushdown is false");
    static_assert(!hasTag || (AssignAddable<Value, Tag> && AssignAddable<Tag, Tag>));
    Index n;
    struct Empty {};
    template <bool Condition, typename T>
    static auto get_default() {
        if constexpr (Condition) return T();
        else return Empty{};
    }
    struct node {
        node *l = nullptr, *r = nullptr;
        Value val;
        [[no_unique_address]] std::conditional_t<hasTag, Tag, Empty> lazy = get_default<hasTag, Tag>();
        Value get_val() {
            if constexpr (pushdown) return val;
            else {
                Value res = val;
                res += lazy;
                return res;
            }
        }
        void up() {
            if constexpr (dynamic) {
                val = Value();
                if (l) val = l->get_val();
                if (r) val = val + r->get_val();
            }
            else {
                val = l->get_val() + r->get_val();
            }
        }
        void up(Index lft, Index rgt) requires (dynamic && hasGet) {
            Index mid = std::midpoint(lft, rgt);
            if (l) val = l->get_val();
            else val = Value::get(lft, mid);
            if (r) val = val + r->get_val();
            else val = val + Value::get(mid, rgt);
        }
        void give_tag(const auto &tag) requires (hasTag) {
            if constexpr (pushdown) val += tag;
            lazy += tag;
        }
        void down(Index lbnd, Index rbnd) requires (hasTag && pushdown) {
            bool need_tag = false;
            if constexpr (hasTag) { 
                if constexpr (std::equality_comparable<Tag>) need_tag = (lazy != Tag());
                else need_tag = true;
            }
            if (!need_tag) return;
            if constexpr (dynamic || persistent) {
                Index mid = std::midpoint(lbnd, rbnd);
                check_node(l, lbnd, mid);
                check_node(r, mid, rbnd);
            }
            l->give_tag(lazy);
            r->give_tag(lazy);
            lazy = Tag();
        }
        node() = default;
        node(const auto &v) : val(v) {}
    };
    node *root = nullptr;
    using NodeAlloc = Allocator<node>;
    void initialize(Index l, Index r, node *&p, const std::vector<Value> &data) {
        if (r - l == 1) 
            return p = NodeAlloc::allocate(data[l]), void();
        p = NodeAlloc::allocate();
        Index mid = std::midpoint(l, r);
        initialize(l, mid, p->l, data);
        initialize(mid, r, p->r, data);
        p->up();
    }
    static void check_node(node *&p, Index l, Index r) requires (dynamic || persistent) {
        bool allocated = false; 
        if constexpr (dynamic) if (!p) {
            allocated = true;
            if constexpr (hasGet) p = NodeAlloc::allocate(Value::get(l, r));
            else p = NodeAlloc::allocate();
        }
        if constexpr (persistent) if (!allocated) p = NodeAlloc::allocate(*p);
    }
    Value range_prod(Index L, Index R, Index l, Index r, node *p) {
        if constexpr (dynamic) {
            if (!p) {
                if constexpr (hasGet) return Value::get(std::max(L, l), std::min(R, r));
                return Value();
            }
        }
        if (L <= l && R >= r)
            return p->get_val();
        if constexpr (hasTag && pushdown) p->down(l, r);
        Index mid = std::midpoint(l, r);
        if constexpr (pushdown) {
            if (R <= mid) return range_prod(L, R, l, mid, p->l);
            if (L >= mid) return range_prod(L, R, mid, r, p->r);
            return range_prod(L, R, l, mid, p->l) + range_prod(L, R, mid, r, p->r); 
        }
        else {
            Value res = R <= mid ? range_prod(L, R, l, mid, p->l) :
                        L >= mid ? range_prod(L, R, mid, r, p->r) :
                        range_prod(L, R, l, mid, p->l) + range_prod(L, R, mid, r, p->r);
            res += p->lazy;
            return res;
        }
    }
    void update(node *&p, Index l, Index r) {
        if constexpr (dynamic && hasGet) p->up(l, r);
        else p->up();
    }
    void modify(Index x, Index l, Index r, node *&p, const Value &v) {
        if constexpr (dynamic || persistent) check_node(p, l, r);
        if (r - l == 1)
            return p->val = v, void();
        if constexpr (hasTag && pushdown) p->down(l, r);
        Index mid = std::midpoint(l, r);
        if constexpr (pushdown) {
            if (x < mid) modify(x, l, mid, p->l, v);
            else modify(x, mid, r, p->r, v);
        }
        else {
            static_assert(AssignSubtractable<Value, Tag>);
            Value nv = v;
            nv -= p->lazy;
            if (x < mid) modify(x, l, mid, p->l, nv);
            else modify(x, mid, r, p->r, nv);
        }
        update(p, l, r);
    }
    void transform(Index x, Index l, Index r, node *&p, const auto &func) {
        if constexpr (dynamic || persistent) check_node(p, l, r);
        if (r - l == 1)
            return func(p->val), void();
        if constexpr (hasTag && pushdown) p->down(l, r);
        Index mid = std::midpoint(l, r);
        if (x < mid) transform(x, l, mid, p->l, func);
        else transform(x, mid, r, p->r, func);
        update(p, l, r);
    }
    void range_transform(Index L, Index R, Index l, Index r, node *&p, const auto &tag) requires (hasTag) {
        if constexpr (dynamic || persistent) check_node(p, l, r);
        if (L <= l && R >= r)
            return p->give_tag(tag);
        if constexpr (pushdown) p->down(l, r);
        Index mid = std::midpoint(l, r);
        if (L < mid) range_transform(L, R, l, mid, p->l, tag);
        if (R > mid) range_transform(L, R, mid, r, p->r, tag);
        update(p, l, r);
    }
    void range_transform_beats(Index L, Index R, Index l, Index r, node *&p, const auto &tag, const auto &tag_condition, auto... tag_sum) requires (hasTag) {
        if constexpr (dynamic || persistent) check_node(p, l, r);
        if (L <= l && R >= r && tag_condition([&]{
            if constexpr (pushdown) return p->val;
            else {
                Value res = p->get_val();
                ((res += tag_sum), ...);
                return res;
            }
        }()))
            return p->give_tag(tag);
        assert(r - l > 1);
        if constexpr (pushdown) p->down(l, r);
        else ((tag_sum += p->lazy), ...);
        Index mid = std::midpoint(l, r);
        if (L < mid) range_transform_beats(L, R, l, mid, p->l, tag, tag_condition, tag_sum...);
        if (R > mid) range_transform_beats(L, R, mid, r, p->r, tag, tag_condition, tag_sum...);
        update(p, l, r);
    }
    Index range_left_search(Index L, Index R, Index l, Index r, node *p, const auto &condition, auto... tag_sum) {
        if constexpr (!dynamic) if (!p) return R;
        if (r - l == 1) {
            if (!condition([&]{
                if constexpr (pushdown) return p->val;
                else {
                    Value res = p->get_val();
                    ((res += tag_sum), ...);
                    return res;
                }
            }()))
                return R;
            return l;
        }
        Index mid = std::midpoint(l, r);
        if constexpr (hasTag && pushdown) p->down(l, r);
        if constexpr (!pushdown) ((tag_sum += p->lazy), ...);
        if (L <= l && R >= r) {
            if (p->l && condition([&]{
                if constexpr (pushdown) return p->l->val;
                else {
                    Value res = p->l->get_val();
                    ((res += tag_sum), ...);
                    return res;
                }
            }()))
                return range_left_search(L, R, l, mid, p->l, condition, tag_sum...);
            return range_left_search(L, R, mid, r, p->r, condition, tag_sum...);
        }
        Index left = R;
        if (L < mid) left = range_left_search(L, R, l, mid, p->l, condition, tag_sum...);
        if (left == R) {
            if (R > mid) return range_left_search(L, R, mid, r, p->r, condition, tag_sum...);
            return R;
        }
        return left;
    }
    Index range_right_search(Index L, Index R, Index l, Index r, node *p, const auto &condition, auto... tag_sum) {
        if constexpr (!dynamic) if (!p) return L - 1;
        if (r - l == 1) {
            if (!condition([&]{
                if constexpr (pushdown) return p->val;
                else {
                    Value res = p->get_val();
                    ((res += tag_sum), ...);
                    return res;
                }
            }()))
                return L - 1;
            return l;
        }
        Index mid = std::midpoint(l, r);
        if constexpr (hasTag && pushdown) p->down(l, r);
        if constexpr (!pushdown) ((tag_sum += p->lazy), ...);
        if (L <= l && R >= r) {
            if (p->r && condition([&]{
                if constexpr (pushdown) return p->r->val;
                else {
                    Value res = p->r->get_val();
                    ((res += tag_sum), ...);
                    return res;
                }
            }()))
                return range_right_search(L, R, mid, r, p->r, condition, tag_sum...);
            return range_right_search(L, R, l, mid, p->l, condition, tag_sum...);
        }
        Index right = L - 1;
        if (R > mid) right = range_right_search(L, R, mid, r, p->r, condition, tag_sum...);
        if (right == L - 1) {
            if (L < mid) return range_right_search(L, R, l, mid, p->l, condition, tag_sum...);
            return L - 1;
        }
        return right;
    }
    Value get(Index x, Index l, Index r, node *p) {
        std::conditional_t<!pushdown, Tag, Empty> tag{};
        while (p && r - l > 1) {
            if constexpr (hasTag && pushdown) p->down(l, r);
            if constexpr (!pushdown) tag += p->lazy;
            Index mid = std::midpoint(l, r);
            if (x < mid) r = mid, p = p->l;
            else l = mid, p = p->r;
        }
        Value res = [&]() -> Value {
            if (p) return p->get_val();
            if constexpr (hasGet) return Value::get(x, x + 1);
            else return Value();
        }();
        if constexpr (!pushdown) res += tag;
        return res;
    }
    void range_copy(Index L, Index R, Index l, Index r, node *&p, node *&q) requires (pushdown && persistent) {
        if (L <= l && R >= r)
            return p = q, void();
        if constexpr (dynamic || persistent) check_node(p, l, r);
        if constexpr (hasTag && pushdown) p->down(l, r), q->down(l, r);
        Index mid = std::midpoint(l, r);
        if (L < mid) range_copy(L, R, l, mid, p->l, q->l);
        if (R > mid) range_copy(L, R, mid, r, p->r, q->r);
        update(p, l, r);
    }
    void printnode(Index l, Index r, node *p) {
        std::cerr << "[" << l << ", " << r << "): ";
        if constexpr (hasTag) std::cerr << "val = " << p->val << ", tag = " << p->lazy;
        else std::cerr << p->val;
        std::cerr << "\n";
    }
    void printinfo(Index L, Index R, Index l, Index r, node *p) {
        printnode(l, r, p);
        if (L <= l && R >= r)
            return;
        Index mid = std::midpoint(l, r);
        if (L < mid) printinfo(L, R, l, mid, p->l);
        if (R > mid) printinfo(L, R, mid, r, p->r);
    }
    void printall(Index l, Index r, node *p) {
        printnode(l, r, p);
        if (r - l == 1) return;
        Index mid = std::midpoint(l, r);
        printall(l, mid, p->l);
        printall(mid, r, p->r);
    }
public:
    PointerSegmentTree(const std::vector<Value> &data): n(data.size()), root(nullptr) { 
        initialize(0, n, root, data);
    }
    PointerSegmentTree(Index size) requires (!dynamic) : PointerSegmentTree(std::vector<Value>(size)) {}
    PointerSegmentTree(Index size = 0) requires (dynamic || persistent) : n(size), root(nullptr) {}
    Value get(Index x) {
        assert(0 <= x && x < n);
        return get(x, 0, n, root);
    }
    Value range_prod(Index l, Index r) {
        assert(0 <= l && r <= n);
        assert(l <= r);
        if (l == r) return Value();
        return range_prod(l, r, 0, n, root);
    }
    void modify(Index x, const Value &v) {
        assert(0 <= x && x < n);
        modify(x, 0, n, root, v);
    }
    void transform(Index x, const auto &func) {
        assert(0 <= x && x < n);
        transform(x, 0, n, root, func);
    }
    void range_transform(Index l, Index r, const auto &tag) requires (hasTag) {
        assert(0 <= l && r <= n);
        assert(l <= r);
        if (l < r)
            range_transform(l, r, 0, n, root, tag);
    }
    void range_transform_beats(Index l, Index r, const auto &tag, const auto &tag_condition) requires (hasTag) {
        assert(0 <= l && r <= n);
        assert(l <= r);
        if (l < r)
            range_transform_beats(l, r, 0, n, root, tag, tag_condition);
    }
    /*
       For the given element range [l, r)
       Perform segment tree binary search within the range with left half first 
       return fail if the node is empty
     */
    Index range_left_search(const auto &condition, Index l = -1, Index r = -1) {
        if (l == -1 && r == -1) l = 0, r = n;
        assert(0 <= l && r <= n);
        assert(l <= r);
        if (l == r) return r;
        return range_left_search(l, r, 0, n, root, condition);
    }
    /*
       For the given element range (l, r]
       Perform segment tree binary search within the range with right half first 
     */
    Index range_right_search(const auto &condition, Index l = -1, Index r = -1) {
        if (l == -1 && r == -1) l = -1, r = n - 1;
        ++l, ++r;
        assert(0 <= l && r <= n);
        assert(l <= r);
        if (l == r) return l - 1;
        return range_right_search(l, r, 0, n, root, condition);
    }
    void range_copy(Index l, Index r, PointerSegmentTree &other) requires (pushdown && persistent) {
        assert(0 <= l && r <= n);
        assert(l <= r);
        if (l < r)
            range_copy(l, r, 0, n, root, other.root);
    }
    void printinfo(Index l, Index r) {
        assert(0 <= l && r <= n);
        assert(l <= r);
        std::cerr << "\e[1;33mInfo [" << l << ", " << r << "):\n";
        if (l < r) 
            printinfo(l, r, 0, n, root);
        std::cerr << "\e[0m\n";
    }
    void printall() {
        std::cerr << "\e[1;33mInfo all:\n";
        printall(0, n, root);
        std::cerr << "\e[0m\n";
    }
};
