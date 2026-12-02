#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

#define MOD 1000000007

int main(void)
{
    unsigned n;
    scanf("%u", &n);
    uint64_t a = 2, ans = 1;
    while (n > 0) {
        if (n % 2 == 1) {
            ans = (ans * a) % MOD;
        }
        a = (a * a) % MOD;
        n /= 2;
    }
    printf("%" PRIu64 "\n", ans);
    return 0;
}