#include <stdio.h>

int main(void)
{
    unsigned n;
    scanf("%u", &n);
    if (n == 1) {
        printf("1\n");
        return 0;
    }
    if (n <= 3) {
        printf("NO SOLUTION\n");
        return 0;
    }
    for (unsigned i = 2; i <= n; i += 2) {
        printf("%u ", i);
    }
    for (unsigned i = 1; i <= n; i += 2) {
        printf("%u ", i);
    }
    printf("\n");
    return 0;
}