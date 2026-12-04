# Multiset (`std::multiset`)

**Trigger:** Need a dynamically sorted collection that allows **duplicates**, with $O(\log n)$ insert, delete, and binary search (`lower_bound` / `upper_bound`. For example, greedily picking and removing the largest available value $\le x$ (like [CSES Concert Tickets](https://cses.fi/problemset/task/1091)).

## Core Idea
Backed by a self-balancing BST (Red-Black Tree in C++). Elements stay sorted at all times, and unlike `std::set`, duplicate values are kept instead of deduplicated.

**Complexity:** $O(\log n)$ for `insert`, `erase` (by iterator), `find`, `lower_bound`, `upper_bound`. $O(1)$ for `begin()` (min) and `rbegin()` (max).

## C++
```cpp
#include <set>

std::multiset<int> ms;
ms.insert(5);
ms.insert(5);
ms.insert(3);

// Find the largest element <= x (CSES Concert Tickets pattern)
auto it = ms.upper_bound(x); // first element strictly > x
if (it == ms.begin()) {
    // no element <= x exists
} else {
    --it;                    // step back to largest element <= x
    int best = *it;
    ms.erase(it);            // erase ONLY this one occurrence
}
```

## Python
Python's standard library has **no** balanced BST (`bisect` on a `list` is $O(n)$ for insert/delete).
* If you only need min/max with deletions: use `heapq` with lazy deletion.
* If you need arbitrary `lower_bound` / `upper_bound` + delete (like [CSES Concert Tickets](https://cses.fi/problemset/task/1091)): either switch to C++ or use coordinate compression + a Fenwick tree / DSU.

## Gotchas
* **`ms.erase(val)` deletes ALL copies of `val`!** To remove just one occurrence, always pass an iterator: `ms.erase(it)` or `ms.erase(ms.find(val))` (check `!= ms.end()` first).
* **Use member binary search:** Call `ms.upper_bound(x)` ($O(\log n)$), **never** `std::upper_bound(ms.begin(), ms.end(), x)` (that's $O(n)$ on non-random-access iterators and will TLE).
* **`ms.count(val)` can be slow:** It runs in $O(\log n + k)$ where $k$ is the number of duplicates. Use `ms.find(val) != ms.end()` to check existence in $O(\log n)$.
* **No indexing:** `ms[i]` doesn't exist, and `std::distance` is $O(n)$. If you need $k$-th smallest element, use a Fenwick tree or GNU PBDS `tree`.