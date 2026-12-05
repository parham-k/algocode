#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int cmp(const void* a, const void* b)
{
    char c1 = *(const char*)a, c2 = *(const char*)b;
    return (c1 > c2) - (c1 < c2);
}

uint16_t factorial(uint16_t n)
{
    if (n < 2) {
        return 1;
    }
    return n * factorial(n - 1);
}

uint16_t num_strs(char* s)
{
    uint16_t n = factorial(strlen(s));
    uint16_t d = 1;
    for (size_t i = 1; s[i] != '\0'; i++) {
        if (s[i] == s[i - 1]) {
            ++d;
        } else {
            n /= factorial(d);
            d = 1;
        }
    }
    return n / factorial(d);
}

void solve(char* s, char* curr, size_t i, uint8_t used)
{
    if (s[i] == '\0') {
        printf("%s\n", curr);
        return;
    }
    char p = '\0';
    for (size_t j = 0; s[j] != '\0'; j++) {
        if (used & (1U << j) || s[j] == p) {
            continue;
        }
        p = s[j];
        curr[i] = s[j];
        solve(s, curr, i + 1, used | (1U << j));
    }
}

int main(void)
{
    char s[9];
    char t[9] = "";
    scanf("%8s", s);
    qsort(s, strlen(s), sizeof(char), cmp);
    printf("%" PRIu16 "\n", num_strs(s));
    solve(s, t, 0, 0);
    return 0;
}