#include <array>
#include <vector>

class Solution {
public:
    bool isValidSudoku(const std::vector<std::vector<char>>& board) {
        std::array<int, 9> rows{};
        std::array<int, 9> cols{};
        std::array<int, 9> boxes{};

        for (int r = 0; r < 9; ++r) {
            for (int c = 0; c < 9; ++c) {
                char ch = board[r][c];
                if (ch == '.') {
                    continue;
                }

                int bit = 1 << (ch - '1');
                int box = (r / 3) * 3 + (c / 3);

                if ((rows[r] & bit) || (cols[c] & bit) || (boxes[box] & bit)) {
                    return false;
                }

                rows[r] |= bit;
                cols[c] |= bit;
                boxes[box] |= bit;
            }
        }

        return true;
    }
};