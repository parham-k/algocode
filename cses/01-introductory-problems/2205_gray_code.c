#include <stdio.h>

void print_binary(unsigned x, unsigned n)
{
    char b[n + 1];
    b[n] = '\0';
    for (int i = n - 1; i >= 0; i--) {
        b[i] = x % 2 == 0 ? '0' : '1';
        x /= 2;
    }
    printf("%s\n", b);
}

unsigned to_gray(unsigned x) { return x ^ (x >> 1); }

int main(void)
{
    unsigned n;
    scanf("%u", &n);
    for (unsigned i = 0; i < 1U << n; i++) {
        print_binary(to_gray(i), n);
    }
    return 0;
}