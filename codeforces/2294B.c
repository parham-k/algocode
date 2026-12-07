#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

uint32_t ceil2(uint32_t k) { return k % 2 == 0 ? k / 2 : k / 2 + 1; }

int main(void)
{
    uint16_t t;
    uint32_t x, k;
    scanf("%" SCNu16, &t);
    while (t--) {
        scanf("%" SCNu32 " %" SCNu32, &x, &k);
        printf(k + k / 2 <= x && x <= 2 * k + ceil2(k) ? "YES\n" : "NO\n");
    }
    return 0;
}