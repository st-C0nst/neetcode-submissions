#include <unordered_map>

class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        std::unordered_map<int,int> num_map;
        for (const auto [idx, n] : nums | std::views::enumerate) {
            if (auto it = num_map.find(target - n); it != num_map.end()) {
                return {it->second, static_cast<int>(idx)};
            }
            num_map[n] = static_cast<int>(idx);
        }
        return {-1,-1};
    }
};
