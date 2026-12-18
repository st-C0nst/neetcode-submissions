#include <print>
namespace rg = std::ranges;
namespace vs = std::views;
class Solution {
public:
    static bool can_eat(auto&& piles, int hours, int rate) {
        for (auto p : piles) {
            if (hours <= 0) return false;
            auto time = (p + rate - 1)  / rate;
            hours -= time;
            if (hours < 0) return false;
        }
        
        return true;
    }
    int minEatingSpeed(vector<int>& piles, int h) {
        rg::sort(piles, std::greater<>{});
        
        int max_rate = piles[0];
        int min_rate = 1;

        auto rates = vs::iota(min_rate, max_rate + 1);
        auto optimal_rate = *rg::partition_point(rates, [hours = h, &piles](const auto rate){
            return !can_eat(piles,hours, rate);
            } );
        return optimal_rate;
    }
};
