#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "assumption.hpp"

#include "String/Automaton.hpp"

template<typename Transition = trans::Lowercase, typename State = void>
struct Machine : Automaton<Transition, State> {
    using Base = Automaton<Transition, State>;
    explicit Machine(int n = 1) : Base(n) {}
    using Base::new_state;
    using Base::clone_state;
    using Base::set_next;
    using Base::ensure;
    using Base::reset;
};

template<typename T>
concept HasState = requires(T &a) { a[0]; };

static_assert(!HasState<Machine<>>);
static_assert(HasState<Machine<trans::Digits, int>>);
static_assert(sizeof(trans::Chars<"ATCG">) == 4 * sizeof(int));

template<typename Transition>
void check(const std::vector<typename Transition::symbol_type> &symbols) {
    using T = typename Transition::symbol_type;
    Machine<Transition, int> a(2);
    const auto &view = a;
    std::vector<std::map<T, int>> expected(2);
    a[0] = -1;
    std::mt19937 rng(880301);
    for (int i = 0; i < 2000; ++i) {
        int u = rng() % expected.size();
        T c = symbols[rng() % symbols.size()];
        int v = expected[u].contains(c) ? expected[u].at(c) : -1;
        assert(view.next(u, c) == v);
        if (i % 4 < 2) {
            if (v == -1) {
                v = expected[u][c] = int(expected.size());
                expected.emplace_back();
            }
            int id = a.ensure(u, c);
            assert(id == v && a.ensure(u, c) == id);
        }
        else if (i % 4 == 2) {
            int dst = rng() % expected.size();
            a.set_next(u, c, dst);
            expected[u][c] = dst;
        }
        else {
            a.set_next(u, c, -1);
            expected[u].erase(c);
        }
        assert(a.size() == int(expected.size()));
    }
    a.reserve(2 * a.size());
    assert(view[0] == -1 && view[1] == 0);
    for (int u = 0; u < a.size(); ++u) {
        std::map<T, int> actual;
        for (auto [c, v] : view.edges(u)) {
            assert(view.next(u, c) == v && v >= 0 && !actual.contains(c));
            actual[c] = v;
        }
        assert(actual == expected[u]);
    }
    a.reset(2);
    assert(a.size() == 2 && a[0] == 0 && a[1] == 0);
    assert(std::ranges::distance(a.edges(0)) == 0);
    a.set_next(1, symbols[0], 0);
    assert(a.ensure(1, symbols[0]) == 0 && a.size() == 2);
    a.set_next(1, symbols[1], 1);
    a[1] = 42;
    int clone = a.clone_state(1);
    assert(clone == 2 && a.size() == 3 && a[clone] == 42);
    assert(a.next(clone, symbols[0]) == 0 && a.next(clone, symbols[1]) == 1);
    a[clone] = 13;
    a.set_next(clone, symbols[0], clone);
    a.set_next(1, symbols[1], -1);
    assert(a[1] == 42 && a.next(1, symbols[0]) == 0 && a.next(clone, symbols[1]) == 1);
    a.reset();
    assert(a.size() == 1 && a.next(0, symbols[0]) == -1);
}

void test() {
    check<trans::Lowercase>({'a', 'm', 'z'});
    check<trans::Uppercase>({'A', 'M', 'Z'});
    check<trans::Digits>({'0', '5', '9'});
    check<trans::Chars<"ATCG">>({'A', 'T', 'C', 'G'});
    check<trans::Ints<5>>({0, 2, 4});
    check<trans::Hash<long long>>({LLONG_MIN, -1, 0, 1LL << 50, LLONG_MAX});
    std::vector<unsigned char> bytes(256);
    std::iota(bytes.begin(), bytes.end(), 0);
    check<trans::Byte>(bytes);

    Machine<> lower;
    assert(lower.next(0, 'A') == -1);
    int child = lower.ensure(0, 'a');
    int copy = lower.clone_state(0);
    assert(lower.next(copy, 'a') == child);
    Machine<trans::Ints<5>> ids;
    assert(ids.next(0, -1) == -1 && ids.next(0, 5) == -1);
    Machine<trans::Chars<"ATCG">> dna;
    for (char c : std::string_view("GCTA")) dna.ensure(0, c);
    std::string order;
    for (auto [c, v] : dna.edges(0)) order += c;
    assert(order == "ATCG" && dna.next(0, 'N') == -1);

    trans::Chars<"\0\xff"> binary;
    binary.set('\0', 0);
    binary.set('\xff', 1);
    assert(binary.get('\0') == 0 && binary.get('\xff') == 1);

    // An AC fallback from AT to TC is not an explicit child of AT.
    Machine<trans::Chars<"ATCG">, int> ac;
    int a = ac.ensure(0, 'A'), t = ac.ensure(0, 'T');
    int at = ac.ensure(a, 'T'), tc = ac.ensure(t, 'C');
    ac[at] = t;
    assert(ac.next(at, 'C') == -1 && ac.next(ac[at], 'C') == tc);
    assert(std::ranges::distance(ac.edges(at)) == 0);

    // A key may refer to state data in the same vector that ensure grows.
    Machine<trans::Hash<std::string>, std::string> words(0);
    int root = words.new_state();
    words[root] = "first";
    int v = words.ensure(root, words[root]);
    assert(v == 1 && words.next(root, "first") == v);
    assert(words.next(root, "missing") == -1 && std::ranges::distance(words.edges(root)) == 1);
    int clone = words.clone_state(root);
    words[root].clear();
    words.set_next(root, "first", -1);
    assert(words[clone] == "first" && words.next(clone, "first") == v);
}

int main() {
    test();
    int a, b;
    if (std::cin >> a >> b) std::cout << a + b << '\n';
}
