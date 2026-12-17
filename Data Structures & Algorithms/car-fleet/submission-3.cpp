#include <ranges>
#include <print>

namespace vs = std::views;
namespace rg = std::ranges;
class Solution {
public:
    static double get_arrival_time(const double distance, const double speed) {
        return distance / speed;
    }
    void print_r(auto range) {
        for (const auto v : range) {
            std::print("{}, ", v);
        }
        std::println("");
    }
    int carFleet(int target, vector<int>& position, vector<int>& speed) {
        rg::sort(vs::zip(position, speed), {}, [](const auto p) {
            return std::get<0>(p);
        });
        
        stack<double> arrivals;
        for (const auto arrival_time : vs::zip(position, speed) | vs::transform([t=target](const auto data) {
            auto [p, s] = data;
            auto d = t - p;
            return get_arrival_time(d, s);
        })) {
            while (!arrivals.empty() && 
                arrival_time >= arrivals.top()) {
                arrivals.pop();
            }
            arrivals.push(arrival_time);
        }
        return arrivals.size();
    }
};
