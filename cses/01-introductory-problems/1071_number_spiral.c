#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

int main(void)
{
    uint64_t T, x, y;
    scanf("%" PRIu64, &T);
    uint64_t ans;
    while (T--) {
        scanf("%" PRIu64 "%" PRIu64, &x, &y);
        if (x < y) {
            ans = (y - 1) * (y - 1);
            ans += y & 1 ? 2 * y - x : x;
        } else {
            ans = (x - 1) * (x - 1);
            ans += x & 1 ? y : 2 * x - y;
        }
        printf("%" PRIu64 "\n", ans);
    }
}