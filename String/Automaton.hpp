#pragma once

namespace trans {
namespace detail {

template<typename T, int First, int N>
struct Range {
    using symbol_type = T;
    static constexpr int size = N;
    static int index(T c) { return First <= c && c < First + N ? c - First : -1; }
    static T symbol(int i) { return static_cast<T>(First + i); }
};

template<std::size_t N>
struct FixedString {
    char data[N];
    constexpr FixedString(const char (&s)[N]) { std::copy_n(s, N, data); }
};

template<FixedString S>
struct Alphabet {
    using symbol_type = char;
    static constexpr int size = sizeof(S.data) - 1;
    static constexpr auto table = [] {
        std::array<int, 256> pos;
        pos.fill(-1);
        for (int i = 0; i < size; ++i) pos[static_cast<unsigned char>(S.data[i])] = i;
        return pos;
    }();
    static_assert(std::ranges::count(table, -1) == 256 - size, "Duplicate symbol in trans::Chars");
    static int index(char c) { return table[static_cast<unsigned char>(c)]; }
    static char symbol(int i) { return S.data[i]; }
};

template<typename A>
class Dense {
    static_assert(A::size > 0);
    std::array<int, A::size> to;
public:
    using symbol_type = typename A::symbol_type;
    Dense() { to.fill(-1); }
    int get(symbol_type c) const {
        int i = A::index(c);
        return i == -1 ? -1 : to[i];
    }
    void set(symbol_type c, int v) {
        int i = A::index(c);
        assert(i != -1 && v >= -1);
        to[i] = v;
    }
    auto edges() const {
        return std::views::iota(0, A::size)
             | std::views::filter([this](int i) { return to[i] != -1; })
             | std::views::transform([this](int i) { return std::pair(A::symbol(i), to[i]); });
    }
};

} // namespace detail

using Lowercase = detail::Dense<detail::Range<char, 'a', 26>>;
using Uppercase = detail::Dense<detail::Range<char, 'A', 26>>;
using Digits = detail::Dense<detail::Range<char, '0', 10>>;
using Byte = detail::Dense<detail::Range<unsigned char, 0, 256>>;
template<int N> using Ints = detail::Dense<detail::Range<int, 0, N>>;
template<detail::FixedString S> using Chars = detail::Dense<detail::Alphabet<S>>;

template<typename T, typename Hasher = std::hash<T>>
class Hash {
    std::unordered_map<T, int, Hasher> to;
public:
    using symbol_type = T;
    int get(const T &c) const {
        auto it = to.find(c);
        return it == to.end() ? -1 : it->second;
    }
    void set(const T &c, int v) {
        assert(v >= -1);
        if (v == -1) to.erase(c);
        else to.insert_or_assign(c, v);
    }
    auto edges() const { return std::views::all(to); }
};

} // namespace trans

// State IDs stay valid across growth. References and edge views may be invalidated.
template<typename Transition = trans::Lowercase, typename State = void>
class Automaton {
    struct Empty {};
    struct Node {
        Transition out;
        [[no_unique_address]] std::conditional_t<std::is_void_v<State>, Empty, State> data{};
    };
    std::vector<Node> nodes;

public:
    using symbol_type = typename Transition::symbol_type;
    int size() const { return static_cast<int>(nodes.size()); }
    void reserve(int n) {
        assert(n >= 0);
        nodes.reserve(n);
    }
    auto& operator[](int u) requires (!std::is_void_v<State>) { return nodes[u].data; }
    const auto& operator[](int u) const requires (!std::is_void_v<State>) { return nodes[u].data; }

    // Only explicit transitions, with -1 for a missing edge.
    int next(int u, const symbol_type &c) const {
        assert(0 <= u && u < size());
        return nodes[u].out.get(c);
    }
    decltype(auto) edges(int u) const {
        assert(0 <= u && u < size());
        return nodes[u].out.edges();
    }

protected:
    explicit Automaton(int n = 1) { reset(n); }
    void reset(int n = 1) {
        assert(n >= 0);
        nodes.clear();
        nodes.resize(n);
    }
    int new_state() {
        int v = size();
        assert(v < std::numeric_limits<int>::max());
        nodes.emplace_back();
        return v;
    }
    // Copy the payload and outgoing edges, keeping their destination IDs.
    int clone_state(int u) requires std::is_copy_constructible_v<Node> {
        int v = size();
        assert(0 <= u && u < v && v < std::numeric_limits<int>::max());
        nodes.push_back(nodes[u]);
        return v;
    }
    void set_next(int u, const symbol_type &c, int v) {
        assert(0 <= u && u < size() && -1 <= v && v < size());
        nodes[u].out.set(c, v);
    }
    // Copy c before growing nodes in case it comes from a state's payload.
    int ensure(int u, symbol_type c) {
        int v = next(u, c);
        if (v == -1) {
            v = new_state();
            set_next(u, c, v);
        }
        return v;
    }
};
