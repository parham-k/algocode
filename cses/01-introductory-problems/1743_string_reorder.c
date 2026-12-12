#include <stdio.h>
#include <stdlib.h>

#define MAX_LENGTH 1000000
#define STR_HELPER(x) #x
#define STR(x) STR_HELPER(x)

int next(const unsigned* a, int current)
{
    while (++current < 26) {
        if (a[current] > 0) {
            return current;
        }
    }
    return current;
}

char* make_string(const char* s)
{
    unsigned counts[26] = {0};
    size_t n = 0;
    unsigned max_count = 0;
    for (; s[n] != '\0'; n++) {
        size_t c = (size_t)(s[n] - 'A');
        if (++counts[c] > max_count) {
            max_count = counts[c];
        }
    }
    if (max_count > (n + 1) / 2) {
        return NULL;
    }
    char* ans = malloc(n + 1);
    ans[n] = '\0';
    size_t remaining, chosen;
    for (size_t i = 0; i < n; i++) {
        remaining = n - i;
        chosen = 26;
        for (int c = 0; c < 26; c++) {
            if (counts[c] * 2 > remaining) {
                chosen = c;
                break;
            }
        }
        if (chosen == 26) {
            chosen = counts[0] > 0 ? 0 : next(counts, 0);
            if (i > 0 && ans[i - 1] == (char)('A' + chosen)) {
                chosen = next(counts, chosen);
            }
        }
        ans[i] = (char)('A' + chosen);
        --counts[chosen];
    }
    return ans;
}

int main(void)
{
    static char s[MAX_LENGTH + 1];
    scanf("%" STR(MAX_LENGTH) "s", s);
    char* t = make_string(s);
    if (t == NULL) {
        printf("-1\n");
    } else {
        printf("%s\n", t);
        free(t);
    }
    return 0;
}