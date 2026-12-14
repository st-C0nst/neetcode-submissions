#include <array>
class Solution {
public:
    using u8 = std::uint8_t;
    using Counter = std::array<u8, 26>;
    static void count_string(std::string_view str, Counter& counter) {
        for (const auto s : str) {
            ++counter[s - 'a'];
        }
    }
    
    bool isAnagram(string s, string t) {
        Counter counts{};
        count_string(s, counts);
        for (const auto s : t) {
            --counts[s - 'a'];
        }
        return std::ranges::all_of(counts, [](const auto n) {
            return n == 0;
        });
    }
};
