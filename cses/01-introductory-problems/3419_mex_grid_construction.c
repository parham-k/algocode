#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    uint8_t n;
    scanf("%" SCNu8, &n);
    for (size_t i = 0; i < n; i++) {
        for (size_t j = 0; j < n; j++) {
            printf("%" PRIu8 " ", i ^ j);
        }
        printf("\n");
    }
    return 0;
}