#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "assumption.hpp"

#include "String/Trie.hpp"

template<typename Transition>
void check(const std::vector<typename Transition::symbol_type> &alphabet) {
    using Word = std::vector<typename Transition::symbol_type>;
    Trie<Transition, int> trie;
    std::map<Word, int> id;
    std::vector<Word> paths(1);
    id[{}] = 0;
    std::mt19937 rng(880301);

    for (int i = 0; i < 500; ++i) {
        int start = rng() % 2 ? 0 : rng() % paths.size();
        Word s(rng() % 8);
        for (auto &c : s) c = alphabet[rng() % alphabet.size()];

        Word prefix = paths[start];
        std::vector<int> path{start};
        int before = trie.size();
        for (auto c : s) {
            prefix.push_back(c);
            auto [it, created] = id.emplace(prefix, int(paths.size()));
            if (created) paths.push_back(prefix);
            path.push_back(it->second);
        }

        const auto &view = trie;
        int visited = 0;
        auto visit = [&](int u, int depth) {
            assert(depth == visited && u == path[depth] && u < before);
            ++visited;
        };
        int found = view.walk(s, visit, start);
        int expected = path.back() < before ? path.back() : -1;
        assert(found == expected && view.find_path(s, start) == expected);
        assert(visited == std::ranges::count_if(path, [&](int u) { return u < before; }));
        assert(trie.size() == before);

        visited = 0;
        int end = trie.insert(s, [&](int u, int depth, bool created) {
            assert(depth == visited && u == path[depth] && created == (u >= before));
            if (created) assert(trie[u] == 0);
            trie[u] = u;
            ++visited;
        }, start);
        assert(visited == int(path.size()) && end == path.back());
        assert(view.find_path(prefix) == end && view[end] == end);
        assert(trie.insert(s, start) == end && trie.size() == int(paths.size()));
    }
}

void test() {
    Trie<> trie;
    trie.reserve(16);
    int apple = trie.insert("apple");
    int app = trie.find_path(std::string_view("app"));
    int apply = trie.insert("ly", app);
    assert(app != -1 && apple != apply && trie.size() == 7);
    assert(trie.find_path(std::string("apply")) == apply);
    assert(trie.ensure(app, 'l') == trie.find_path("appl"));
    assert(trie.find_path("ape") == -1 && trie.find_path("A") == -1);

    std::vector<int> seen;
    int result = trie.walk("lz", [&](int u, int depth) {
        assert(depth == int(seen.size()));
        seen.push_back(u);
    }, app);
    assert(result == -1 && seen == std::vector<int>({app, trie.next(app, 'l')}));
    assert(trie.insert("") == trie.root && trie.find_path("", app) == app);

    Trie<trans::Lowercase, int> info;
    auto visit = [&](int u, int) { ++info[u]; };
    info.insert("abc", visit);
    info.insert("abd", visit);
    assert(info[0] == 2 && info[info.find_path("ab")] == 2);
    assert(info[info.find_path("abc")] == 1);
    info.clear();
    assert(info.size() == 1 && info[0] == 0 && info.find_path("a") == -1);

    Trie<trans::Byte> bytes;
    int end = bytes.insert("a\0b");
    assert(bytes.size() == 4 && bytes.find_path(std::string_view("a\0b", 3)) == end);
    assert(bytes.find_path(std::array{'a', '\0', 'b'}) == end);
    char buf[8] = "ab";
    const char *ptr = buf;
    int ab = bytes.insert(buf);
    assert(bytes.find_path(ptr) == ab && ab != end);
    char raw[] = {'a', 'b'};
    assert(bytes.find_path(raw) == ab);

    Trie<trans::Hash<long long>> sparse;
    std::istringstream stream("1 -2 0");
    int v = sparse.insert(std::views::istream<int>(stream));
    assert(sparse.find_path(std::array{1LL, -2LL, 0LL}) == v);

    check<trans::Chars<"ATCG">>({'A', 'T', 'C', 'G'});
    check<trans::Ints<3>>({0, 1, 2});
    check<trans::Hash<long long>>({LLONG_MIN, 0, -1, 1LL << 45, LLONG_MAX});
}

int main() {
    test();
    int a, b;
    if (std::cin >> a >> b) std::cout << a + b << '\n';
}
