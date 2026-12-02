#include <stdio.h>

int main(void)
{
    unsigned long n;
    scanf("%lu", &n);
    unsigned long ans = 0;
    for (unsigned long p = 5; p <= n; p *= 5) {
        ans += n / p;
    }
    printf("%lu\n", ans);
    return 0;
}