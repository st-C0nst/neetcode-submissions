#include <ranges>
#include <print>
namespace vs = std::views;
class Solution {
public:
    struct Data {
        int height;
        int pos;
    };
    static void print_stack(stack<Data> st) {
        vector<Data> vals;
        while (!st.empty()) {
            auto d = st.top();
            st.pop();
            vals.push_back(d);
        }
        for (const auto v : vals | vs::reverse) {
            std::print("{}, ", v.height);
        }
        std::println("");
    }
    static int process_stack(auto position, auto height, auto&& mins, auto init_area = 0) {
        auto max_area = init_area;
        while (!mins.empty() && height <= mins.top().height) {
            auto [prev_height, _] = mins.top();
            mins.pop();
            auto prev_pos = mins.empty() ? -1 : mins.top().pos;
            int area = prev_height * (position - prev_pos - 1);
            max_area = std::max(area, max_area);
        }
        return max_area;
    }
    
    static int find_max(auto&& heights) {
        stack<Data> prev_mins;
        int max_area = 0;

        for (const auto [curr_pos, h] : heights | vs::enumerate) {
            max_area = max(process_stack(curr_pos,h, prev_mins, max_area), max_area);
            prev_mins.push({h, (int)curr_pos});
        }
        max_area = max(process_stack(heights.size(),0, prev_mins, max_area), max_area);
        
        return max_area;
    }
    int largestRectangleArea(vector<int>& heights) {
        return find_max(heights);
    }
};
