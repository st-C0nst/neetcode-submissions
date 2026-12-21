#include <deque>

class Solution {
public:
    static void add_num(int n, int idx, auto&& maxes) {
        while (!maxes.empty() && maxes.back().second < n) {
            maxes.pop_back();
        }
        maxes.push_back({idx,n});
    }
    static void remove_num(int idx, auto&& maxes) {
        if (maxes.empty()) return;
        if (maxes.front().first <= idx) {
            maxes.pop_front();
        }
    }
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        deque<pair<int,int>> maxes;
        vector<int> res;
        res.reserve(k);
        int l = 0;
        for (int r = 0; r < nums.size(); ++r) {
            add_num(nums[r], r, maxes);
            
            if (r - l + 1 == k) {
                res.push_back(maxes.front().second);
            }
            
            if (r-l+1 >= k) {
                remove_num(l, maxes);
                ++l;
            }
        }
        return res;
    }
};
