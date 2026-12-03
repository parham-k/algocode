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
    unsigned n, x;
    scanf("%u %u", &n, &x);
    unsigned* p = malloc(n * sizeof *p);
    for (size_t i = 0; i < n; i++) {
        scanf("%u", &p[i]);
    }
    qsort(p, n, sizeof *p, cmp);
    size_t i = 0, j = n - 1;
    unsigned ans = 0;
    while (i < j) {
        if (p[i] + p[j] <= x) {
            ++i;
        }
        ++ans;
        --j;
    }
    if (i == j) {
        ++ans;
    }
    printf("%u\n", ans);
    free(p);
    p = NULL;
    return 0;
}