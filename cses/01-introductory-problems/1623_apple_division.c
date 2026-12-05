#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

void solve(unsigned* a, size_t n, size_t i, uint64_t s1, uint64_t s2, uint64_t* ans)
{
    if (i == n) {
        uint64_t abs_diff = s1 > s2 ? s1 - s2 : s2 - s1;
        if (abs_diff < *ans) {
            *ans = abs_diff;
        }
        return;
    }
    solve(a, n, i + 1, s1 + a[i], s2, ans);
    solve(a, n, i + 1, s1, s2 + a[i], ans);
}

int main(void)
{
    uint8_t n;
    scanf("%" SCNu8, &n);
    unsigned* a = malloc(n * sizeof *a);
    for (size_t i = 0; i < n; i++) {
        scanf("%u", &a[i]);
    }
    uint64_t ans = -1;
    solve(a, n, 0, 0, 0, &ans);
    printf("%" PRIu64 "\n", ans);
    return 0;
}
