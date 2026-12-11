#include <array>
#include <iostream>
#include <queue>
#include <stdint.h>
#include <vector>

constexpr std::array<std::array<int8_t, 2>, 8> MOVES = {
  {{-2, -1}, {-2, 1}, {-1, -2}, {-1, 2}, {1, -2}, {1, 2}, {2, -1}, {2, 1}}
};

std::vector<std::vector<uint16_t>> make_board(size_t n)
{
    const auto n_int = static_cast<int>(n);
    std::vector<std::vector<uint16_t>> board(n, std::vector<uint16_t>(n));
    std::deque<std::pair<size_t, size_t>> q;
    q.emplace_back(0, 0);
    while (!q.empty()) {
        const auto i1 = q.front().first, j1 = q.front().second;
        q.pop_front();
        for (auto& move : MOVES) {
            const int i2 = static_cast<int>(i1) + move[0];
            const int j2 = static_cast<int>(j1) + move[1];
            auto in_bounds = 0 <= i2 && i2 < n_int && 0 <= j2 && j2 < n_int;
            if (in_bounds && ((i2 != 0 || j2 != 0) && board[i2][j2] == 0)) {
                board[i2][j2] = board[i1][j1] + 1;
                q.emplace_back(i2, j2);
            }
        }
    }
    return board;
}

int main()
{
    size_t n;
    std::cin >> n;
    const auto board = make_board(n);
    for (auto& row : board) {
        for (auto n : row) {
            std::cout << n << " ";
        }
        std::cout << std::endl;
    }
    return 0;
}