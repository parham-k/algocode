#include <stdio.h>

int main(void)
{
    unsigned T, a, b;
    scanf("%u", &T);
    while (T--) {
        scanf("%u %u", &a, &b);
        if ((a + b) % 3 != 0) {
            printf("NO\n");
            continue;
        }
        if (a > b) {
            printf(a <= 2 * b ? "YES\n" : "NO\n");
        } else {
            printf(b <= 2 * a ? "YES\n" : "NO\n");
        }
    }
    return 0;
}