namespace rg = std::ranges;
class Solution {
public:
    static int lower_search(rg::random_access_range auto&& values, int target) {
        int l{0}, r{static_cast<int>(values.size())};
        
        while (l < r) {
            auto mid = (r - l) / 2 + l;
            if (values[mid] == target) {
                return mid;
            }
            if (values[mid] < target) {
                l = mid+1;
            }
            else {
                r = mid;
            }
        }
        return -1;
    }
    int search(vector<int>& nums, int target) {
        return lower_search(nums,target);
    }
};
