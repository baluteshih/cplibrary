---
title: Trie
documentation_of: ../../String/Trie.hpp
---

A trie stores one state per distinct prefix. State IDs start at zero and `Trie<>::root` is always `0`. Calling `insert` twice on the same word returns the same endpoint. Every prefix is searchable, even if it has never been inserted as a complete word.

```cpp
template<typename Transition = trans::Lowercase, typename State = void>
class Trie;
```

## Extending an existing prefix

```cpp
Trie<> trie;
int apple = trie.insert("apple");
int app = trie.find_path("app");
int apply = trie.insert("ly", app);
assert(trie.find_path("le", app) == apple);
assert(trie.find_path("apply") == apply);
assert(trie.find_path("ape") == -1);
assert(trie.size() == 7);
```

## Path operations

| Method | Effect |
|---|---|
| `insert(s, u = root)` | Follow `s` from `u`, creating missing states. Return the endpoint ID |
| `insert(s, f, u = root)` | Insert the same path and call `f` on each visited state |
| `find_path(s, u = root)` | Return the endpoint ID, or `-1` on the first missing edge |
| `walk(s, f, u = root)` | Look up the path and call `f` on each matched state. Return the endpoint ID or `-1` |
| `ensure(u, c)` | Return the child for one symbol, creating it if absent |
| `clear()` | Discard all states and recreate the root with default data |

All path operations return `u` for an empty input. `find_path` and `walk` are const. `Trie` publicly inherits from `Automaton<Transition, State>`, which provides `size()`, `reserve(n)`, `next(u, c)`, `edges(u)` and, when `State` is provided, `trie[u]`. Size counts states including the root.

## Callbacks and state data

Both `insert` and `walk` accept `f(int id, int depth)`. The starting state is visited at depth zero. Each consumed symbol increases the depth by one, relative to the given start. If a lookup fails, callbacks for the longest matching prefix have already run.

`insert` also accepts `f(int id, int depth, bool created)`. The three-argument form takes priority if both forms are callable. `created` is true exactly when that step creates a state. It is always false for the start.

```cpp
Trie<trans::Chars<"ATCG">, int> dna;
auto visit = [&](int u, int depth, bool created) {
    if (created) dna[u] = depth;
};
int at = dna.insert("AT", visit);
dna.insert("AC", visit);
assert(dna[at] == 2);

int matched = 0;
int result = dna.walk("ATG", [&](int, int depth) {
    matched = depth;
});
assert(result == -1 && matched == 2);
```

Callbacks may update state data. Use IDs across insertions because vector growth can invalidate references and edge views. Avoid changing the topology during a traversal.

## Inputs

Use any of the transition types from `Automaton`. Insertions require symbols in the configured alphabet. Strings, string views and input ranges can be passed directly.

```cpp
Trie<trans::Hash<long long>> ids;
int v = ids.insert(std::vector<long long>{1LL << 45, -3, 0});
assert(ids.find_path(std::array{1LL << 45, -3LL, 0LL}) == v);
```

A string literal or other `const char[N]` input drops one trailing null if present and preserves embedded nulls. Writable `char[N]` buffers stop at the first null or the array bound. Character pointers must be null-terminated. For binary data, use a range or a `std::string_view` with an explicit length to keep every byte.

## Complexity

Let $m$ be the input length, $k$ the number of new states and $\sigma$ the dense alphabet size. Assuming constant-time callbacks, payload operations and symbol operations, lookups take $O(m+1)$ time. Insertion takes amortized $O(m+1+k\sigma)$ time with dense transitions. With `trans::Hash`, both bounds are expected $O(m+1)$. Traversal uses $O(1)$ extra space and calls the visitor as it advances.
