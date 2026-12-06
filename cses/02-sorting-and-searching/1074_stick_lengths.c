#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int cmp(const void* a, const void* b)
{
    unsigned x = *(const unsigned*)a;
    unsigned y = *(const unsigned*)b;
    return (x > y) - (x < y);
}

int main(void)
{
    unsigned n;
    scanf("%u", &n);
    unsigned* p = malloc(n * sizeof *p);
    uint64_t s = 0;
    for (size_t i = 0; i < n; i++) {
        scanf("%u", &p[i]);
        s += p[i];
    }
    qsort(p, n, sizeof *p, cmp);
    unsigned m = n % 2 == 0 ? (p[n / 2] + p[n / 2 - 1]) / 2 : p[n / 2];
    uint64_t ans = 0;
    for (size_t i = 0; i < n; i++) {
        ans += p[i] >= m ? p[i] - m : m - p[i];
    }
    printf("%" PRIu64 "\n", ans);
    return 0;
}