#include <iostream>
#include <string>
#include <vector>

template <typename T>
T abs_diff(T a, T b)
{
    return a >= b ? a - b : b - a;
}

bool is_valid(const std::vector<std::pair<size_t, size_t>>& queens, size_t row, size_t col)
{
    for (size_t i = 0; i < queens.size(); i++) {
        if (queens[i].first == row) {
            return false;
        }
        if (queens[i].second == col) {
            return false;
        }
        if (abs_diff(queens[i].first, row) == abs_diff(queens[i].second, col)) {
            return false;
        }
    }
    return true;
}

unsigned solve(const std::vector<std::string>& board,
               size_t col,
               std::vector<std::pair<size_t, size_t>> queens)
{
    unsigned ans = 0;
    for (size_t row = 0; row < board.size(); row++) {
        if (board[row][col] == '*') {
            continue;
        }
        if (is_valid(queens, row, col)) {
            queens.emplace_back(row, col);
            ans += queens.size() == 8 ? 1 : solve(board, col + 1, queens);
            queens.pop_back();
        }
    }
    return ans;
}

int main()
{
    std::vector<std::string> board;
    std::string row;
    for (size_t i = 0; i < 8; i++) {
        std::cin >> row;
        board.push_back(std::move(row));
    }
    std::cout << solve(board, 0, std::vector<std::pair<size_t, size_t>>()) << std::endl;
    return 0;
}