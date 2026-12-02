#include <stdio.h>

int main(void)
{
    unsigned n;
    scanf("%u", &n);
    switch (n % 4) {
    case 0:
        printf("YES\n%u\n", n / 2);
        for (unsigned i = 1; i <= n; i += 4) {
            printf("%u %u ", i, i + 3);
        }
        printf("\n%u\n", n / 2);
        for (unsigned i = 2; i <= n; i += 4) {
            printf("%u %u ", i, i + 1);
        }
        break;
    case 3:
        printf("YES\n%u\n1 2 ", (n + 1) / 2);
        for (unsigned i = 4; i <= n; i += 4) {
            printf("%u %u ", i, i + 3);
        }
        printf("\n%u\n3 ", (n - 1) / 2);
        for (unsigned i = 5; i <= n; i += 4) {
            printf("%u %u ", i, i + 1);
        }
        break;
    default:
        printf("NO\n");
        break;
    }
}