# Modular Exponentiation (`powmod`)

**Trigger:** Compute $a^b \bmod m$ for large exponents ($b \le 10^{18}$), or compute a modular inverse $a^{-1} \bmod p$ when $p$ is prime.

## Core Idea (Binary Exponentiation)
Write the exponent $b$ in binary and build the result by repeatedly squaring the base:
1. Reduce the base first: `a %= m`.
2. While `b > 0`:
   * If `b` is odd (`b & 1`), multiply `res = (res * a) % m`.
   * Square the base: `a = (a * a) % m`.
   * Halve the exponent: `b >>= 1`.

**Complexity:** $O(\log b)$ time, $O(1)$ space.

## C++
```cpp
long long powmod(long long a, long long b, long long m) {
    long long res = 1;
    a %= m;
    while (b > 0) {
        if (b & 1) res = (res * a) % m;
        a = (a * a) % m;
        b >>= 1;
    }
    return res;
}
```
*(If $m > 2 \times 10^9$, `(a * a)` overflows 64-bit signed `long long`—cast to `__int128` during the multiplication: `(__int128)res * a % m`.)*

## Python
In contests, just use the built-in `pow(a, b, m)`—it's implemented in C and handles arbitrarily large integers. For modular inverse (Python 3.8+), `pow(a, -1, m)` works even when `m` isn't prime (as long as $\gcd(a, m) = 1$).

Manual version for reference:
```python
def powmod(a: int, b: int, m: int) -> int:
    res = 1
    a %= m
    while b > 0:
        if b & 1:
            res = (res * a) % m
        a = (a * a) % m
        b >>= 1
    return res
```

## Gotchas
* **Modular inverse (Fermat's Little Theorem):** When $m$ is prime and $m \nmid a$, $a^{-1} \equiv a^{m - 2} \pmod m$. Use `powmod(a, m - 2, m)`.
* **Negative bases in C++:** `a % m` can be negative in C++. Normalize with `a = (a % m + m) % m` if `a` might be negative.
* **Huge exponents ($a^{b^c} \bmod p$):** By Fermat's Little Theorem, reduce the exponent modulo $p - 1$ (when $p$ is prime and $p \nmid a$), not $p$.