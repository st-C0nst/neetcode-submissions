namespace rg = std::ranges;
namespace vs = std::views;
class Solution {
public:
    using u8 = std::uint8_t;
    using Counter = std::array<u8, 9>;
    
    static void incre(Counter& count, unsigned char c) {
        if (c == '.') return;
        ++count[c - '1'];
    }
    static bool validate_count(const Counter& counts) {
        return rg::all_of(counts, [](const auto a) {
            return a <= 1;
        });
    }

    static bool valid_row(rg::input_range auto row) {
        Counter count{};
        for (const auto n : row) {
            
            incre(count, n);
        }
        return validate_count(count);
    }
    // chunk by the vertical strips then process every strip
    static bool valid_strip(rg::input_range auto rows) {
        for (const auto& row : rows) {
            if (!valid_row(row)) {
                return false;
            }
        }

        for (const auto ch : vs::zip(rows[0], rows[1], rows[2]) | vs::chunk(3)) {
            Counter count{};
            for (const auto [a, b, c] : ch) {
                incre(count, a);
                incre(count, b);
                incre(count, c);
            }
            if (!validate_count(count)) {
                return false;
            }
        }
        return true;
    }

    bool isValidSudoku(vector<vector<char>>& board) {
        for (int col{}; col < board[0].size(); ++col) {
            auto valid_col = valid_row(board | vs::transform([col](const auto& row) {
                return row[col];
            }));
            if (!valid_col) {
                return false;
            }
        }
        
        for (const auto& ch : board | vs::chunk(3)) {
            if (!valid_strip(ch)) {
                return false;
            }
        }
        return true;
    }
};
