# Anti-Hash Hacks (Worst-Case Hash Collisions)

**Trigger:** Getting TLE on Codeforces (especially in open hacking) when using `std::unordered_map` / `std::unordered_set` in C++ or `dict` / `set` with **integer keys** in Python.

## Core Idea
Both C++ (`libstdc++`) and Python use deterministic, predictable hash functions for integers:
* **C++ `std::hash<int/long long>`:** Essentially the identity function, modded by a known sequence of prime bucket counts. A hacker can feed multiples of that prime to force every key into the same bucket.
* **Python `hash(int)`:** Literally `hash(x) == x` (for non-negative ints $< 2^{61} - 1$). Python's open addressing table uses power-of-2 sizes, so crafted integer sequences trigger $O(n^2)$ probing. *(Strings/bytes are safe in Python 3 because they use randomized SipHash per process.)*

**Result:** $O(1)$ average operations degrade to $O(n)$ per query ($O(n^2)$ total).

**Fix:** Mix keys with a **runtime random seed** so no fixed test case can predict the bucket mapping.

## C++
Use `splitmix64` seeded with `steady_clock` as a custom hash functor (the standard Codeforces `custom_hash`):

```cpp
#include <chrono>
#include <cstdint>
#include <unordered_map>

struct custom_hash {
    static uint64_t splitmix64(uint64_t x) {
        x += 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }

    size_t operator()(uint64_t x) const {
        static const uint64_t FIXED_RANDOM =
            std::chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + FIXED_RANDOM);
    }
};

std::unordered_map<long long, int, custom_hash> mp;
```

*Alternatives in C++:*
* **`std::map`:** Guaranteed $O(\log n)$ worst-case. If $n \le 2 \times 10^5$ and time isn't super tight, it's zero-hassle and unhackable.
* **GNU PBDS `gp_hash_table<long long, int, custom_hash>`:** Significantly faster than `std::unordered_map` (open addressing instead of separate chaining), still needs `custom_hash`.

## Python
XOR every integer key with a random 64-bit mask generated once at startup:

```python
import random

RANDOM = random.getrandbits(64)

# Wrapper or inline XOR
d = {}
d[x ^ RANDOM] = val

if (q ^ RANDOM) in d:
    ans = d[q ^ RANDOM]
```

Or wrap it cleanly if you're using `Counter` / `defaultdict` heavily:
```python
class SafeInt(int):
    def __hash__(self):
        return super().__hash__() ^ RANDOM
```
*(Inline `x ^ RANDOM` is faster than wrapping in a custom class—prefer inline in tight loops.)*

## Gotchas
* **Don't forget `reserve()` in C++:** Even with `custom_hash`, `std::unordered_map` can be slow due to rehashing. Call `mp.reserve(n)` and `mp.max_load_factor(0.25f)` if you know the approximate size.
* **Pairs/tuples in Python:** `hash((a, b))` can also be collided if both elements are ints—XOR them (`(a ^ RANDOM, b ^ RANDOM)`) or pack them into one int `((a << 32) | b) ^ RANDOM`.
* **Iterating over keys:** If you use `x ^ RANDOM` in Python, remember to XOR back (`k ^ RANDOM`) when reading keys back out of the `dict`/`set`.
