#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

char* at(char* a, size_t m, size_t r, size_t c) { return &a[r * m + c]; }

char to_char(uint8_t choices)
{
    for (uint8_t d = 0; d < 4; d++) {
        if ((choices >> d) & 1U) {
            return 'A' + d;
        }
    }
    return 0;
}

uint8_t to_mask(char c) { return 1U << (c - 'A'); }

void color(char* a, size_t n, size_t m)
{
    uint8_t invalid;
    for (size_t i = 0; i < n; i++) {
        for (size_t j = 0; j < m; j++) {
            invalid = to_mask(*at(a, m, i, j));
            if (i > 0) {
                invalid |= to_mask(*at(a, m, i - 1, j));
            }
            if (j > 0) {
                invalid |= to_mask(*at(a, m, i, j - 1));
            }
            *at(a, m, i, j) = to_char(~invalid);
        }
    }
}

int main(void)
{
    size_t n, m;
    scanf("%zu %zu", &n, &m);
    char* a = malloc(n * m + 1);
    for (size_t r = 0; r < n; r++) {
        scanf("%s", &a[r * m]);
    }
    color(a, n, m);
    size_t j = 0;
    for (size_t i = 0; i < n * m; i++) {
        printf("%c", a[i]);
        if (j++ == m - 1) {
            printf("\n");
            j = 0;
        }
    }
    free(a);
    return 0;
}