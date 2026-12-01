#include <stdio.h>

int main(void)
{
    char dna[1000002];
    scanf("%1000001s", dna);
    unsigned ans = 1, curr = 1;
    for (size_t i = 1; dna[i - 1] != '\0'; ++i) {
        if (dna[i] == dna[i - 1]) {
            ++curr;
        } else {
            ans = curr > ans ? curr : ans;
            curr = 1;
        }
    }
    printf("%u\n", ans);
    return 0;
}