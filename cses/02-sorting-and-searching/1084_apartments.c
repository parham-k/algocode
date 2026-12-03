#include <stdio.h>
#include <stdlib.h>

int cmp(const void* a, const void* b)
{
    unsigned x = *(const unsigned*)a, y = *(const unsigned*)b;
    return (x > y) - (x < y);
}

int main(void)
{
    unsigned n, m;
    int k;
    scanf("%u %u %u", &n, &m, &k);
    int* a = malloc(n * sizeof *a);
    int* b = malloc(m * sizeof *b);
    for (size_t i = 0; i < n; i++) {
        scanf("%u", &a[i]);
    }
    for (size_t i = 0; i < m; i++) {
        scanf("%u", &b[i]);
    }
    qsort(a, n, sizeof *a, cmp);
    qsort(b, m, sizeof *b, cmp);
    size_t i = 0, j = 0;
    unsigned ans = 0;
    while (i < n && j < m) {
        if (a[i] < b[j] - k) {
            ++i;
        } else if (a[i] > b[j] + k) {
            ++j;
        } else {
            ++i;
            ++j;
            ++ans;
        }
    }
    printf("%u\n", ans);
    return 0;
}