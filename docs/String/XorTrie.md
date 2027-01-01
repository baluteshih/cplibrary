---
title: XOR Trie
documentation_of: ../../String/XorTrie.hpp
---

`XorTrie` is a multiset of unsigned integers. It supports order statistics, XOR queries and applying a common XOR mask to every element. Equal values occupy the same leaf and contribute separately to ranks.

```cpp
template<std::unsigned_integral T = unsigned int,
         int Bits = std::numeric_limits<T>::digits>
class XorTrie;
```

`Bits` is the number of bits stored per key, from 1 through the width of `T`. Keys passed to `insert` and masks passed to `xor_all` must fit in `Bits` bits. The element count and the number of allocated states must each fit in `int`.

## Example

```cpp
XorTrie<unsigned, 30> trie;
trie.insert(5);
trie.insert(5);
trie.insert(10);
trie.xor_all(3);                    // 6, 6, 9
assert(trie.count(6) == 2);
assert(trie.kth(2) == 9);
assert(trie.min_xor(7) == 1);       // 6 ^ 7
assert(trie.kth_xor(7, 2) == 14);   // 9 ^ 7
assert(trie.count_xor_less(7, 14) == 2);
trie.erase(6);                      // 6, 9
trie.insert(3);                     // 3, 6, 9
assert(trie.order_of_key(6) == 1);
```

## Operations

| Method | Result or effect |
|---|---|
| `size()` | Number of elements, counting duplicates |
| `empty()` | Whether the multiset is empty |
| `insert(x)` | Insert one occurrence of `x` |
| `erase(x)` | Remove one occurrence and return `true`, or return `false` without changing the multiset if absent |
| `count(x)` | Number of occurrences of `x` |
| `xor_all(x)` | Replace each current element $a$ with $a\oplus x$ |
| `kth(k)` | Element of zero-based rank `k` |
| `kth_xor(x, k)` | Value of zero-based rank `k` among the results $a\oplus x$ |
| `min_xor(x)`, `max_xor(x)` | Minimum or maximum value of $a\oplus x$ |
| `order_of_key(k)` | Number of elements strictly less than `k` |
| `count_xor_less(x, k)` | Number of elements satisfying $(a\oplus x)<k$ |

Both `kth` methods require `0 <= k < size()`. Minimum and maximum queries require a nonempty multiset. XOR queries return the XOR result. To recover a minimizing element, use `trie.min_xor(x) ^ x`.

The query operand `x` can use all bits of `T`. Both counting comparisons accept an integral threshold `k` that may be wider than `T`. For example, `XorTrie<unsigned, 32>` accepts `1ULL << 32` as an exclusive upper bound.

## Representation and complexity

Each binary state stores two destination IDs and a subtree count. A physical path $p$ represents $p\oplus m$ for the current mask $m$. Inserting a new key $x$ follows $x\oplus m$, so previous calls to `xor_all` do not change newly inserted values. To select by XOR rank, visit the child producing a zero result bit first and use its count to decide which branch contains the requested rank.

Let $B$ be the configured bit width. `size`, `empty` and `xor_all` take $O(1)$ time. Other operations take $O(B)$ time, amortized for insertion. Erasing an element keeps its path available for reuse. The trie stores at most $1+BD$ states, where $D$ counts distinct physical keys ever inserted.
