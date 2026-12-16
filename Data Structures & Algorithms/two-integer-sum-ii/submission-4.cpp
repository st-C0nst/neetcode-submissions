#include <utility>
class Solution {
public:
    vector<int> twoSum(vector<int>& numbers, int target) {
        int l = 0;
        int r = numbers.size() - 1;

        while (r > l) {
            const auto nl = numbers[l];
            const auto nr = numbers[r];
            const auto sum = nl + nr;
            if (sum == target) {
                return {l + 1, r + 1};
            }
            else if (sum > target) {
                --r;
            }
            else {
                ++l;
            }
        }
        std::unreachable();
    }
};
