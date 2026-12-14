#include <unordered_set>

class Solution {
public:
    bool hasDuplicate(vector<int>& nums) {
        std::ranges::sort(nums);
        auto non_unique = std::ranges::unique(nums);
        return !std::ranges::empty(non_unique);
    }
};