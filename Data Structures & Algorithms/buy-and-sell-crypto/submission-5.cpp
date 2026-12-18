namespace rg = std::ranges;
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        stack<int> max_prices;
        auto max_profit{0};

        for (const auto p : prices) {
            auto buy_price = max_prices.empty() ? std::numeric_limits<int>::max() : max_prices.top();
            max_profit = rg::max(p - buy_price, max_profit);

            if (max_prices.empty() || p < max_prices.top()) {
                max_prices.push(p);
            }
        }
        return max_profit;
    }
};

// in this problem we want to continually look back and find the prev max.. this is like a monotonic stack problem, however, because we dont care about the prev values we pop, we can just store the prev best