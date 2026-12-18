#include <ranges>
#include <print>

namespace rg = std::ranges;
namespace vs = std::views;

class Solution {
public:
    static auto generate_height_prefixes(rg::input_range auto&& heights) {
        using T = rg::range_value_t<decltype(heights)>;
        std::vector<T> prefixes(heights.size());
        std::vector<T> suffixes(heights.size());

        std::exclusive_scan(heights.begin(), heights.end(), prefixes.begin(), 0,rg::max);
        std::exclusive_scan(heights.rbegin(), heights.rend(), suffixes.rbegin(), 0, rg::max);

        return pair{prefixes, suffixes};
    }

    static auto generate_total_water(auto&& heights, auto&& prefixes, auto&& suffixes) {
        auto total_water{0};

        for (const auto [height, left_bound, right_bound] : vs::zip(heights, prefixes, suffixes)) {
            auto water = rg::max(rg::min(left_bound, right_bound) - height, 0);
            total_water += water;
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
        auto [prefixes, suffixes] = generate_height_prefixes(height);
        // print_range(prefixes);
        // print_range(suffixes);
        
        
        return generate_total_water(height,prefixes, suffixes);
    }
};

// if at every given point I knew the max height seen to right and max 
// height seen to left, I would know the heights of water being collected
// can use prefix sums to track this

// forward pass to get monotonic increases heights from left, also do reverse pass, construct the two only increasing height arrays. they
// should say the height for every index. so at some index we say the max height to the left and right

// would this be inclusive or exclusive sum?