class Solution {
public:
    using u8 = std::uint8_t;
    using Counter = std::array<u8, 26>;
    
    static Counter count_chars(std::string_view str) {
        Counter counts{};
        for (const auto c : str) {
            ++counts[c-'a'];
        }
        return counts;
    }

    using Size = std::size_t;
    
    struct CountHash {
        Size seed{};
        Size operator()(const Counter& counter) const {
            return std::ranges::fold_left(counter,seed,[](const Size seed, const auto value) {
                return seed ^ (std::hash<u8>{}(value) + 0x9e3779b9 + (seed << 6) + (seed >> 2));
            });
        }
    };
    
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        std::unordered_map<Counter, std::vector<std::string>, CountHash> anagram_map;
        for (auto& str : strs) {
            auto count = count_chars(str);
            anagram_map[std::move(count)].push_back(std::move(str));
        }
        return anagram_map | std::views::values | std::ranges::to<vector<vector<string>>>();
    }
};
