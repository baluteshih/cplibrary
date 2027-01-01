---
title: Automaton
documentation_of: ../../String/Automaton.hpp
---

`Automaton` is a base class for tries and other deterministic string automata. Each state has at most one explicit outgoing edge for each symbol. The derived class defines the entry states, the meaning of each state's data and any fallback rules.

```cpp
template<typename Transition = trans::Lowercase, typename State = void>
class Automaton;
```

State IDs are consecutive `int` values starting at zero. The missing edge marker is `-1`, so an edge back to state `0` is valid. With `State = void` there is no payload or subscript operator.

## Example

```cpp
struct DnaTrie : Automaton<trans::Chars<"ATCG">, int> {
    int insert(std::string_view s) {
        int u = 0;
        for (char c : s) u = ensure(u, c);
        ++(*this)[u];
        return u;
    }
};

DnaTrie trie;
int at = trie.insert("AT");
trie.insert("AT");
trie.insert("TC");
assert(trie[at] == 2);
assert(trie.next(at, 'C') == -1);

for (auto [c, v] : trie.edges(0)) {
    assert(trie.next(0, c) == v);  // c is 'A' or 'T'
}
```

In Aho–Corasick, a separate `go(u, c)` can follow failure links. In the example above, `go` from `AT` on `C` would reach `TC`. The explicit edges of `AT` remain empty.

## Transition types

| Type | Symbol type | Alphabet and iteration order |
|---|---|---|
| `trans::Lowercase` | `char` | `a` through `z` |
| `trans::Uppercase` | `char` | `A` through `Z` |
| `trans::Digits` | `char` | `0` through `9` |
| `trans::Byte` | `unsigned char` | All 256 byte values |
| `trans::Chars<"ATCG">` | `char` | Distinct characters in the given order |
| `trans::Ints<N>` | `int` | Integers from `0` through `N - 1` |
| `trans::Hash<T, Hasher>` | `T` | Any hashable key, unspecified order |

The dense types use an array of $\sigma$ state IDs per state, where $\sigma>0$ is the alphabet size. `Chars` builds one shared byte-to-index table at compile time. Duplicate characters are rejected. `Hash` uses an `std::unordered_map` per state and defaults to `std::hash<T>`. For example, `trans::Hash<long long>` supports large and negative symbols without coordinate compression.

A custom transition type supplies `symbol_type` and three operations on one state's outgoing edges. The default constructor creates an empty row. `get(c) const` returns the destination or `-1`. `set(c, v)` assigns a destination or removes the edge when `v == -1`. `edges() const` returns a range of existing `(symbol, destination)` pairs.

## Public interface

| Method | Effect |
|---|---|
| `size()` | Number of states, including entries |
| `reserve(n)` | Reserve storage for at least `n` states without creating any |
| `a[u]` | Mutable or const reference to the payload of state `u` when `State` is provided |
| `next(u, c)` | Look up an explicit edge without inserting anything. Missing edges and symbols outside a dense alphabet return `-1` |
| `edges(u)` | Read-only range of outgoing edges using the original symbols |

IDs remain valid as states are added. Growing the state vector can invalidate references and edge views. Finish iterating a row before mutating it or growing the vector.

## Protected interface

| Method | Effect |
|---|---|
| `Automaton(n = 1)` | Create `n` initial states with empty transitions and value-initialized data |
| `reset(n = 1)` | Discard all states and recreate `n` initial states |
| `new_state()` | Append an empty state and return its ID |
| `clone_state(u)` | Append a copy of state `u` and return the new ID |
| `set_next(u, c, v)` | Create or redirect the edge. Use `v = -1` to remove it |
| `ensure(u, c)` | Return the existing destination, or append a state and connect it |

Pass valid state IDs and use symbols in the configured alphabet when writing edges. The state count must fit in `int`. A derived class that calls `reset` must also reinitialize its own fields.

`clone_state(u)` requires copyable transition storage and payload. It copies the payload using its copy constructor and gives the clone its own outgoing edges. Destination IDs stay unchanged, so a self-loop on `u` becomes an edge from the clone to `u`. Incoming edges and descendants are untouched.

### Multiple entries

A palindromic tree can reserve two roots, even when the input symbols are large integers. The lengths and suffix links belong to the derived class.

```cpp
struct PalState {
    int len = 0, link = 0;
};

struct PalRoots : Automaton<trans::Hash<long long>, PalState> {
    static constexpr int odd_root = 0, even_root = 1;
    int last = even_root;

    PalRoots() : Automaton(2) {
        (*this)[odd_root] = {-1, odd_root};
        (*this)[even_root] = {0, odd_root};
    }
};
```

## Complexity

The following bounds assume constant-time payload operations, key comparisons and hashing. Appending states uses amortized vector growth. For hash transitions, $b_u$ is the number of buckets at state $u$. Iterating the built-in edge ranges allocates no additional storage.

| Operation | Dense | Hash |
|---|---|---|
| Initialize one state | $O(\sigma)$ | $O(1)$ |
| `clone_state(u)` | $O(\sigma)$ | $O(\deg(u)+b_u)$ |
| `next` or `set_next` | $O(1)$ | Expected amortized $O(1)$ |
| `ensure` on a missing edge | $O(\sigma)$ | Expected amortized $O(1)$ |
| Iterate `edges(u)` | $O(\sigma)$ | $O(\deg(u))$ |
