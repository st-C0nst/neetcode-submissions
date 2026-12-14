#include <unordered_set>

class Solution {
public:
    bool hasDuplicate(vector<int>& nums) {
        std::unordered_set<int> num_set;
        
        for (const auto n : nums) {
            if (num_set.contains(n)) {
                return true;
            }
            num_set.insert(n);
        }
        
        return false;
    }
};