#include <inttypes.h>
#include <stdio.h>

int main(void)
{
    int t, n, a, ans;
    scanf("%d", &t);
    while (t--) {
        scanf("%d", &n);
        ans = 16;
        for (uint8_t i = 0; i < n; i++) {
            scanf("%d", &a);
            if (a % 3 != 2 && a < ans) {
                ans = a;
            }
        }
        if (ans == 16) {
            printf("-1\n");
        } else {
            printf("%d\n", ans);
        }
    }
    return 0;
}