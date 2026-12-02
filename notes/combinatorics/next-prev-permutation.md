# Next & Previous Permutation

**Trigger:** Generate the lexicographically next or previous permutation in-place, handle duplicate elements cleanly, or iterate permutations without `itertools.permutations` blowing up memory.

## Core Idea (`next_permutation`)
1. **Find the pivot:** Scan from right to left for the first index `i` where `a[i] < a[i + 1]`.
   * If no such `i` exists, the array is already in descending order (the last permutation). Reverse the whole array to wrap around and return `false`.
2. **Find the successor:** Scan from right to left for the first index `j` where `a[j] > a[i]`.
3. **Swap** `a[i]` and `a[j]`.
4. **Reverse the suffix** `a[i + 1:]` (it's guaranteed to be in descending order, so reversing puts it in the smallest ascending order).

*For `prev_permutation`, just flip both comparisons: `a[i] > a[i + 1]` and `a[j] < a[i]`.*

**Complexity:** $O(n)$ worst-case time ($O(1)$ amortized over all $n!$ permutations), $O(1)$ auxiliary space.

## Python
```python
def next_permutation(a: list) -> bool:
    n = len(a)
    i = n - 2
    while i >= 0 and a[i] >= a[i + 1]:
        i -= 1
    if i < 0:
        a.reverse()
        return False

    j = n - 1
    while a[j] <= a[i]:
        j -= 1

    a[i], a[j] = a[j], a[i]
    a[i + 1 :] = reversed(a[i + 1 :])
    return True


def prev_permutation(a: list) -> bool:
    n = len(a)
    i = n - 2
    while i >= 0 and a[i] <= a[i + 1]:
        i -= 1
    if i < 0:
        a.reverse()
        return False

    j = n - 1
    while a[j] >= a[i]:
        j -= 1

    a[i], a[j] = a[j], a[i]
    a[i + 1 :] = reversed(a[i + 1 :])
    return True
```

## C++
In contests, just use `std::next_permutation` and `std::prev_permutation` from `<algorithm>` (remember to `std::sort` first if you want all permutations). Here is the manual version for reference:

```cpp
#include <algorithm>
#include <vector>

template <typename T>
bool next_perm(std::vector<T>& a) {
    int n = static_cast<int>(a.size());
    int i = n - 2;
    while (i >= 0 && a[i] >= a[i + 1]) i--;
    if (i < 0) {
        std::reverse(a.begin(), a.end());
        return false;
    }

    int j = n - 1;
    while (a[j] <= a[i]) j--;

    std::swap(a[i], a[j]);
    std::reverse(a.begin() + i + 1, a.end());
    return true;
}

template <typename T>
bool prev_perm(std::vector<T>& a) {
    int n = static_cast<int>(a.size());
    int i = n - 2;
    while (i >= 0 && a[i] <= a[i + 1]) i--;
    if (i < 0) {
        std::reverse(a.begin(), a.end());
        return false;
    }

    int j = n - 1;
    while (a[j] >= a[i]) j--;

    std::swap(a[i], a[j]);
    std::reverse(a.begin() + i + 1, a.end());
    return true;
}
```

## Gotchas
* **Duplicates:** Using `>=` / `<=` in the `while` loops is what makes this automatically skip duplicate permutations.
* **C++ `do-while` pattern:** To iterate over every unique permutation, sort first and loop with `do { ... } while (std::next_permutation(a.begin(), a.end()));`.