class Solution {
public:
    int find_area(auto& heights, int l, int r) {
        if (l >= r) return 0;
        auto max_area = 0;

        while (l < r) {
            auto width = r - l;
            auto curr_area = width * min(heights[l], heights[r]);
            max_area = max(curr_area, max_area);
            
            // if (heights[l] == heights[r]) {
            //     max_area = max({find_area(heights, l + 1, r), find_area(heights, l, r-1), max_area});
                
            //     return max_area;
            // }
            if (heights[l] < heights[r]) {
                ++l;
                while (r > l && heights[l] <= heights[l-1]) {
                    ++l;
                }
            }
            else {
                --r;
                while (r > l && heights[r] <= heights[r+1])
                --r;
            }
        }
        return max_area;
    }
    int maxArea(vector<int>& heights) {
        int l = 0;
        int r = heights.size() - 1;
        return find_area(heights, l, r);
    }
};
