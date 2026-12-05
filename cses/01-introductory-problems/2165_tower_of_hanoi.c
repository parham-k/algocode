#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

void move(uint8_t n, uint8_t s1, uint8_t s2, uint8_t s3)
{
    if (n == 1) {
        printf("%" PRIu8 " %" PRIu8 "\n", s1, s3);
        return;
    }
    move(n - 1, s1, s3, s2);
    printf("%" PRIu8 " %" PRIu8 "\n", s1, s3);
    move(n - 1, s2, s1, s3);
}

int main(void)
{
    uint8_t n;
    scanf("%" SCNu8, &n);
    printf("%" PRIu32 "\n", (1U << (uint32_t)n) - 1U);
    move(n, 1, 2, 3);
    return 0;
}