class Solution {
public:
    template <typename ValueType>
    struct Counter {
        ValueType& operator[](unsigned char c) {
            return underlying[c - first_char];
        }
      private:  
        static constexpr auto first_char = ' ';
        static constexpr auto num_chars = '~' - first_char + 1;
        array<int, num_chars> underlying{};
    };
    
    int lengthOfLongestSubstring(string s) {
        Counter<int> char_counts{};
        int num_duplicates{0};
        auto max_len{0};
        int l = 0;
        
        for (int r{0}; r < s.size(); ++r) {
            if (++char_counts[s[r]] == 2) {
                ++num_duplicates;
            }
            
            // shrink while invalid
            while (l < s.size() && num_duplicates > 0) {
                if(--char_counts[s[l]] == 1) {
                    --num_duplicates;
                }
                ++l;
            }

            // valid window
            auto len = r - l + 1;
            max_len = std::max(len, max_len);
        }

        return max_len;
    }
};
