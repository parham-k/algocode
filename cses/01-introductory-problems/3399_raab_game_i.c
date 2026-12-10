#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

void solve(uint8_t n, uint8_t a, uint8_t b, uint8_t* p1, uint8_t* p2)
{
    uint8_t ties = n - (a + b);
    for (size_t i = 0; i < ties; i++) {
        p1[i] = i + 1;
        p2[i] = i + 1;
    }
    for (size_t i = 0; i < a + b; i++) {
        p1[ties + i] = ties + ((i + b) % (a + b)) + 1;
        p2[ties + i] = ties + i + 1;
    }
}

void print(uint8_t* p, uint8_t n)
{
    for (size_t i = 0; i < n; i++) {
        printf("%" PRIu8 "%c", p[i], i < n - 1 ? ' ' : '\n');
    }
}

int main(void)
{
    uint16_t t;
    uint8_t n, a, b;
    scanf("%" SCNu16, &t);
    while (t--) {
        scanf("%" SCNu8 " %" SCNu8 " %" SCNu8, &n, &a, &b);
        if (a + b > n || (a == 0) != (b == 0)) {
            printf("NO\n");
            continue;
        }
        uint8_t* p1 = malloc(n * sizeof *p1);
        uint8_t* p2 = malloc(n * sizeof *p2);
        solve(n, a, b, p1, p2);
        printf("YES\n");
        print(p1, n);
        print(p2, n);
        free(p1);
        free(p2);
    }
    return 0;
}