#include <ranges>
#include <print>

namespace rg = std::ranges;
namespace vs = std::views;

class Solution {
public:
    static auto generate_total_water(auto&& heights) {
        auto l{0}, r{static_cast<int>(heights.size() - 1)};
        auto left_bound{0}, right_bound{0};
        auto total_water{0};
        while (l <= r) {
            auto water_line{0};
            auto height{0};
            if (left_bound < right_bound) {
                water_line = left_bound;
                height = heights[l];
                left_bound = rg::max(height, left_bound);
                ++l;
            }
            else {
                water_line = right_bound;
                height = heights[r];
                right_bound = rg::max(height, right_bound);
                --r;
            }

            total_water += rg::max(water_line - height, 0);
        }
        return total_water;
    }
    static void print_range(rg::input_range auto&& range) {
        for (const auto v : range) {
            std::print("{}, ", v);
        }
        std::println("");
    }
    int trap(vector<int>& height) {
        return generate_total_water(height);
    }
};

// if at every given point I knew the max height seen to right and max 
// height seen to left, I would know the heights of water being collected
// can use prefix sums to track this

// forward pass to get monotonic increases heights from left, also do reverse pass, construct the two only increasing height arrays. they
// should say the height for every index. so at some index we say the max height to the left and right

// would this be inclusive or exclusive sum?