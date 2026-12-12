# Fast C Input: Strings & 2D Char Grids

**Trigger:** Reading strings or character grids in C without per-character `scanf` overhead, leftover newline bugs, or off-by-one buffer overflows.

## Strings

### No Spaces (Standard Token)
Prefer a fixed stack buffer (or VLA `char s[n + 1]`) over `malloc` for small `n`—it avoids heap metadata overhead.
```c
#include <stdio.h>

size_t n;
scanf("%zu", &n);
char s[n + 1]; // or char s[MAX_N + 1];
scanf("%s", s); // skips leading whitespace and appends '\0'
```

### Exact `n` Bytes (May Contain Spaces)
Consume the separator after `n`, then read raw bytes with `fread`:
```c
#include <stdio.h>
#include <stdlib.h>

size_t n;
scanf("%zu", &n);
getchar(); // consume the single '\n' or ' ' after n

char *s = malloc(n + 1);
fread(s, 1, n, stdin);
s[n] = '\0';
```

### Full Line with Spaces
```c
char line[1024];
fgets(line, sizeof line, stdin); // keeps trailing '\n' if it fits
```

## 2D Char Grids (Flattened 1D Array)

### No Spaces (e.g., `#`/`.` Grids)
Read row-by-row directly into a flattened buffer. Allocate `n * m + 1` so the final row's `'\0'` stays in bounds (earlier rows' `'\0'` get overwritten by the next row).
```c
#include <stdio.h>
#include <stdlib.h>

static inline char *at(char *a, size_t m, size_t r, size_t c) {
    return &a[r * m + c];
}

int main(void) {
    size_t n, m;
    scanf("%zu %zu", &n, &m);

    char *a = malloc(n * m + 1);
    for (size_t r = 0; r < n; r++) {
        scanf("%s", &a[r * m]);
    }

    // Access cell (r, c) with *at(a, m, r, c)
    free(a);
    return 0;
}
```

### With Spaces
Consume the newline after `n m`, then read `m` bytes per row and discard the line ending:
```c
int ch;
while ((ch = getchar()) != '\n' && ch != EOF) {} // flush rest of header line

char *a = malloc(n * m);
for (size_t r = 0; r < n; r++) {
    fread(&a[r * m], 1, m, stdin);
    while ((ch = getchar()) != '\n' && ch != EOF) {} // handles '\n' and '\r\n'
}
```

## Gotchas
* **Stride is columns (`m`), not rows (`n`):** Flattened row-major indexing is always `r * m + c`.
* **Space goes *before* `%c`:** Use `" %c"` to skip whitespace, never `"% c"`.
* **No dynamic width in `scanf`:** Unlike `printf`, `*` in `scanf` *discards* input. If you need a runtime width limit, build the format string with `snprintf(fmt, sizeof fmt, "%%%zus", n)`.
* **`%c` and `fread` don't null-terminate:** Always allocate `+ 1` and set `s[n] = '\0'` if you plan to pass the buffer to `printf("%s")` or `<string.h>` functions.
* **Stack vs. heap for small `n`:** For `n <= 100`, `malloc` uses more memory than `char s[101]` due to heap chunk headers and alignment.