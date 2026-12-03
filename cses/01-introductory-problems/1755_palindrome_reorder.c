#include <stdio.h>
#include <string.h>

int main(void)
{
    char s[1000001];
    scanf("%1000000s", s);
    size_t n = 0;
    unsigned counts[26] = {0};
    for (size_t i = 0; s[i] != '\0'; i++) {
        ++counts[s[i] - 'A'];
        ++n;
    }
    size_t odd = 26;
    for (size_t i = 0; i < 26; i++) {
        if (counts[i] % 2 == 1) {
            if (odd != 26) {
                printf("NO SOLUTION\n");
                return 0;
            }
            odd = i;
        }
    }
    if (odd != 26) {
        s[n / 2] = 'A' + odd;
    }
    size_t pos = 0;
    for (size_t i = 0; i < 26; i++) {
        size_t half = counts[i] / 2;
        if (half > 0) {
            char c = 'A' + i;
            memset(s + pos, c, half);
            memset(s + n - pos - half, c, half);
            pos += half;
        }
    }
    printf("%s", s);
    return 0;
}