#include <stdio.h>

int main(int, char**)
{
    unsigned long n;
    scanf("%lu", &n);
    while (n != 1) {
        printf("%lu ", n);
        n = n & 1 ? n * 3 + 1 : n / 2;
    }
    printf("%lu\n", n);
    return 0;
}