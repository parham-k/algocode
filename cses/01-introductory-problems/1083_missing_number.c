#include <stdio.h>

int main(void)
{
    unsigned long n, x;
    scanf("%lu", &n);
    unsigned long sum = n * (n + 1) / 2;
    while (--n) {
        scanf("%lu", &x);
        sum -= x;
    }
    printf("%lu\n", sum);
    return 0;
}