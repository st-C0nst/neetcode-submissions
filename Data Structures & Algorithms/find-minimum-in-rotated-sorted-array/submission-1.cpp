class Solution {
public:
    static int search(auto&& nums) {
        int l{0}, r{static_cast<int>(nums.size())};
        while (l < r) {
            auto mid = l + (r-l)/2;
            if (in_right(nums,nums[mid], nums.back())) {
                r = mid;
            }
            else {
                l = mid + 1;
            }
        }
        return r;
    }
    static bool in_right(auto&& nums, int val, int right_bound) {
        return (val <= right_bound);
    }
    int findMin(vector<int> &nums) {
        if (nums[0] < nums.back()) return nums[0];
        auto idx = search(nums);
        return nums[idx];
        
    }
};
