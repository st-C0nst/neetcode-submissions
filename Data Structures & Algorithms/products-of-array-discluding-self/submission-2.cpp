#include <ranges>
#include <print>
namespace rg = std::ranges;
namespace vs = std::views;
class Solution {
public:
    static vector<int> make_prod_arr(rg::input_range auto&& nums) {
        std::vector<int> scan(nums.size());

        std::inclusive_scan(nums.begin(), nums.end(), scan.begin(), std::multiplies{});
        return scan;
    }
    
    static void print_v(auto&& v) {
        std::println("printing range");
        for (const auto a : v) {
            std::print("{},", a);
        }
    }
    vector<int> productExceptSelf(vector<int>& nums) {
        auto prefix = make_prod_arr(nums);
        prefix.insert(prefix.begin(), 1);
        auto postfix = make_prod_arr(nums | vs::reverse) | vs::reverse | rg::to<vector<int>>();
        postfix.push_back(1);

        vector<int> res(nums.size());
        for (std::size_t i{}; i < nums.size(); ++i) {
            res[i] = prefix[i] * postfix[i + 1];
        }
        return res;
    }
};
