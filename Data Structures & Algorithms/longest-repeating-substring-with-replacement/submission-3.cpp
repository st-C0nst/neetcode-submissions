class Solution {
public:
    template <typename ValueType = int>
    struct AsciiCounter {
        ValueType& operator[](unsigned char c) {
            return counts[c-smallest_char];
        }
        
        private:
        static constexpr auto largest_char = 'Z';
        static constexpr auto smallest_char = 'A';
        static constexpr auto num_chars = largest_char - smallest_char + 1;
        array<ValueType, num_chars> counts{};
    };
    int characterReplacement(string s, int k) {
        AsciiCounter counter{};
        int l{0};
        auto max_len{0};
        auto dom_count{0};
        for (int r = 0; r < s.size(); ++r) {
            // invalid window shrink
            dom_count = std::max(++counter[s[r]], dom_count);
            
            if ((r - l + 1) - dom_count > k) {
                --counter[s[l]];
                ++l;
            }

            
            max_len = std::max(max_len, r - l + 1);
        }
        return max_len;
    }
};
