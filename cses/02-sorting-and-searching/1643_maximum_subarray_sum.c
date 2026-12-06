#include <inttypes.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    unsigned n;
    scanf("%u", &n);
    int* x = malloc(n * sizeof *x);
    int m = INT_MIN;
    for (size_t i = 0; i < n; i++) {
        scanf("%u", &x[i]);
        m = x[i] < 0 && x[i] > m ? x[i] : m;
    }
    int64_t curr = 0, ans = 0;
    for (size_t i = 0; i < n; i++) {
        curr = x[i] + curr <= 0 ? 0 : curr + x[i];
        ans = curr >= ans ? curr : ans;
    }
    printf("%" PRId64 "\n", ans > 0 ? ans : m);
    return 0;
}