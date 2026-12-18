namespace rg = std::ranges;
class Solution {
public:
    static int find_in_sorted(auto&& nums, int target) {
        if (auto it = rg::upper_bound(nums, target); it != nums.begin() && *(it-1) == target) {
            return rg::distance(nums.begin(),it - 1);
        }
        return -1;
    }
    int find_in_rotated(auto&& nums, const int target) {
        int l{0};
        auto r{nums.size()};
        bool t_in_r = in_right(target, nums.back());
        
        while (l < r) {
            auto mid = l + (r-l)/2;
            if (nums[mid] == target) return mid;
            if (in_right(nums[mid], nums.back())) {
                if (nums[mid] > target) {
                    r = mid;
                }
                else if (t_in_r){
                    l = mid + 1;
                }
                else {
                    r = mid;
                }
            }
            else {
                if (nums[mid] < target) {
                    l = mid + 1;
                }
                else if (!t_in_r) {
                    r = mid;
                }
                else {
                    l = mid +1;
                }
            }
        }
        return -1;
    }
    
    static bool in_right(int val, int r_bound) {
        return val <= r_bound;
    }
    
    int search(vector<int>& nums, int target) {
        if (nums.front() < nums.back()) {
            return find_in_sorted(nums,target);
        }
        return find_in_rotated(nums,target);
    }
};
