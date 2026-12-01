#include <stdio.h>

int main(void)
{
    unsigned n, x0, x;
    scanf("%u", &n);
    scanf("%u", &x0);
    unsigned long ans = 0;
    while (--n) {
        scanf("%u", &x);
        if (x < x0) {
            ans += x0 - x;
        } else {
            x0 = x;
        }
    }
    printf("%lu", ans);
    return 0;
}