#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

uint8_t get_prefix_repeat_length(char* s, uint8_t n)
{
    for (uint8_t i = 1; i < n; i++) {
        if (s[i] != s[i - 1]) {
            return i;
        }
    }
    return n;
}

int main(void)
{
    uint16_t t, n;
    scanf("%" SCNu16, &t);
    char s[101];
    while (t--) {
        scanf("%" SCNu8, &n);
        scanf("%100s", s);
        printf("%" PRIu8 "\n", get_prefix_repeat_length(s, n));
    }
    return 0;
}