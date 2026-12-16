#include <ranges>
#include <print>
#include <algorithm>

class Solution {
public:
    static std::unordered_map<int, int> count_freqs(std::ranges::input_range auto&& values) {
        std::unordered_map<int,int> freqs;
        for (const auto v : values) {
            ++freqs[v];
        }
        return freqs;
    }
    
    vector<int> topKFrequent(vector<int>& nums, int k) {
        auto freqs = count_freqs(nums);
        auto unique_nums = freqs | std::views::keys | std::ranges::to<vector<int>>();
        std::println("unique nums");
        for (const auto a : unique_nums) std::print("{}, ", a);
        
        std::ranges::partial_sort(unique_nums, unique_nums.begin() + k, [&freqs](const auto a, const auto b){
            return freqs[a] > freqs[b];
        });
        return std::vector<int>(unique_nums.begin(), unique_nums.begin() + k);
    }
};
// partial sort does this for us
