#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    unsigned n, a;
    scanf("%u", &n);
    unsigned* idx = malloc(n * sizeof *idx);
    for (size_t i = 0; i < n; i++) {
        scanf("%u", &a);
        idx[a - 1] = i;
    }
    unsigned ans = 1;
    size_t p = idx[0];
    for (unsigned i = 1; i < n; i++) {
        if (idx[i] < p) {
            ++ans;
        }
        p = idx[i];
    }
    printf("%u\n", ans);
    return 0;
}