#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

uint8_t query(uint64_t k)
{
    uint64_t start = 1;
    uint64_t count = 9;
    uint8_t len = 1;
    while (k > count * len) {
        k -= count * len;
        start *= 10;
        count *= 10;
        ++len;
    }
    k--;
    uint64_t num = start + k / len;
    uint8_t pos = k % len;
    for (uint8_t i = 0; i < len - 1 - pos; ++i) {
        num /= 10;
    }
    return num % 10;
}

int main(void)
{
    unsigned q;
    uint64_t k;
    scanf("%u", &q);
    while (q--) {
        scanf("%" SCNu64, &k);
        printf("%" PRIu8 "\n", query(k));
    }
    return 0;
}