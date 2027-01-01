#pragma once

#include "Algebra/NullFunc.hpp"
#include "String/Automaton.hpp"

template<typename Transition = trans::Lowercase, typename State = void>
class Trie : public Automaton<Transition, State> {
    using super = Automaton<Transition, State>;

    template<typename Range>
    static decltype(auto) symbols(Range &s) {
        if constexpr (std::is_bounded_array_v<Range> && std::is_convertible_v<Range&, std::string_view>) {
            std::string_view v(s, std::size(s));
            // Preserve embedded nulls in literals. A writable C buffer may have spare capacity.
            if constexpr (std::is_const_v<Range>) v.remove_suffix(v.back() == '\0');
            else v = v.substr(0, v.find('\0'));
            return v;
        }
        else if constexpr (std::is_pointer_v<Range>) return std::string_view(s);
        else return (s);
    }

public:
    static constexpr int root = 0;
    using super::ensure;
    Trie() = default;
    void clear() { this->reset(); }

    // Call f on the starting state and each successive prefix, including existing ones.
    template<typename F>
    requires (std::invocable<F&, int, int> || std::invocable<F&, int, int, bool>)
    int insert(auto &&s, F &&f, int u = root) {
        assert(0 <= u && u < this->size());
        int depth = 0;
        auto visit = [&](bool created) {
            if constexpr (std::invocable<F&, int, int, bool>) std::invoke(f, u, depth, created);
            else std::invoke(f, u, depth);
        };
        visit(false);
        for (auto &&c : symbols(s)) {
            int n = this->size();
            u = ensure(u, c);
            ++depth;
            visit(u == n);
        }
        return u;
    }
    int insert(auto &&s, int u = root) {
        return insert(s, NullFunc{}, u);
    }

    // A missing edge stops the walk after the longest matching prefix.
    template<typename F>
    int walk(auto &&s, F &&f, int u = root) const {
        assert(0 <= u && u < this->size());
        int depth = 0;
        std::invoke(f, u, depth);
        for (auto &&c : symbols(s)) {
            u = this->next(u, c);
            if (u == -1) return -1;
            std::invoke(f, u, ++depth);
        }
        return u;
    }
    int find_path(auto &&s, int u = root) const {
        return walk(s, NullFunc{}, u);
    }
};
