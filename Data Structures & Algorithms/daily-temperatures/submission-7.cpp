#include <ranges>
namespace rg = std::ranges;
namespace vs = std::views;
class Solution {
public:
    using Size = std::size_t;
    struct Temp {
        Size day;
        int temp;
    };
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        stack<Temp> temps;
        vector<int> results(temperatures.size());

        for (const auto [day, temp] : temperatures | vs::enumerate) {
            while (!temps.empty() && temp > temps.top().temp) {
                auto [prev_day, prev_temp] = temps.top();
                temps.pop();

                results[prev_day] = day - prev_day;
            }
            temps.push({static_cast<Size>(day), temp});
        }
        return results;
    }
};
