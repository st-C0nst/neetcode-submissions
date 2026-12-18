#include <ranges>
namespace rg = std::ranges;

class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        
        auto upper_row = rg::upper_bound(matrix, target, {}, [](const auto& row){
            return row[0];
        });
        // not in any rows
        if (upper_row == matrix.begin()) {
            return false;
        }
        auto& target_row = *(upper_row - 1);
        
        auto res = rg::lower_bound(target_row, target);
        if (res != target_row.end() && *res == target) {
            return true;
        }
        return false;
    }
};
