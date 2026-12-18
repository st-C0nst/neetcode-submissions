#include <ranges>
namespace rg = std::ranges;

class Solution {
public:
    int search(vector<int>& nums, int target) {
        auto it = rg::lower_bound(nums, target);
        if (it != nums.end() && *it == target) {
            return rg::distance(nums.begin(), it);
        }
        return -1;
    }
};
