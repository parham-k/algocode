#include <inttypes.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

void dfs(char* path, size_t step, size_t i, size_t j, bool visited[7][7], uint32_t* ans)
{
    if (i == 6 && j == 0) {
        *ans += (step == 48);
        return;
    }
    bool up = i > 0 && !visited[i - 1][j];
    bool down = i < 6 && !visited[i + 1][j];
    bool left = j > 0 && !visited[i][j - 1];
    bool right = j < 6 && !visited[i][j + 1];
    if (up == down && left == right && left != up) {
        return;
    }
    visited[i][j] = true;
    if ((path[step] == '?' || path[step] == 'U') && up) {
        dfs(path, step + 1, i - 1, j, visited, ans);
    }
    if ((path[step] == '?' || path[step] == 'D') && down) {
        dfs(path, step + 1, i + 1, j, visited, ans);
    }
    if ((path[step] == '?' || path[step] == 'L') && left) {
        dfs(path, step + 1, i, j - 1, visited, ans);
    }
    if ((path[step] == '?' || path[step] == 'R') && right) {
        dfs(path, step + 1, i, j + 1, visited, ans);
    }
    visited[i][j] = false;
}

int main(void)
{
    char path[49];
    scanf("%48s", path);
    uint32_t ans = 0;
    bool visited[7][7] = {false};
    dfs(path, 0, 0, 0, visited, &ans);
    printf("%" PRIu32 "\n", ans);
    return 0;
}