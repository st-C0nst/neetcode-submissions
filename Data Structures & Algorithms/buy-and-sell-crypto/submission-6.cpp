namespace rg = std::ranges;
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        auto min_price{std::numeric_limits<int>::max()};
        auto max_profit{0};

        for (const auto p : prices) {
            max_profit = rg::max(p - min_price, max_profit);
            min_price = rg::min(p, min_price);
        }
        return max_profit;
    }
};

// in this problem we want to continually look back and find the prev max.. this is like a monotonic stack problem, however, because we dont care about the prev values we pop, we can just store the prev best
// actually a prefix array is better, however, since we dont need
// to get the prev max for random indexes we can just do the track prev best answer