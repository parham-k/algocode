#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

int main(void)
{
    unsigned n;
    scanf("%u", &n);
    for (uint64_t k = 1; k <= n; k++) {
        if (k == 1) {
            printf("0\n");
            continue;
        }
        uint64_t ans = (k * k * (k * k - 1)) / 2 - 4 * (k - 1) * (k - 2);
        printf("%" PRIu64 "\n", ans);
    }
    return 0;
}