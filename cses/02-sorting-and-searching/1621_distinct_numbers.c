#include <stdio.h>
#include <stdlib.h>

int cmp(const void* a, const void* b)
{
    unsigned arg1 = *(const unsigned*)a;
    unsigned arg2 = *(const unsigned*)b;
    return (arg1 > arg2) - (arg1 < arg2);
}

int main(void)
{
    size_t n;
    unsigned* a;
    scanf("%zu", &n);
    a = malloc(n * sizeof *a);
    for (size_t i = 0; i < n; i++) {
        scanf("%u", &a[i]);
    }
    qsort(a, n, sizeof *a, cmp);
    unsigned ans = 1;
    for (size_t i = 1; i < n; i++) {
        if (a[i] != a[i - 1]) {
            ++ans;
        }
    }
    printf("%u", ans);
    free(a);
    a = NULL;
    return 0;
}