
class Solution {
public:
    struct CharCounter {
        auto& operator[](unsigned char c) {
            return counts[c-fc];
        }
        private:
        static constexpr auto fc = 'a';
        static constexpr auto lc = 'z';
        static constexpr auto num_c = lc - fc + 1;
        array<int, num_c> counts{};
    };
    bool checkInclusion(string s1, string s2) {
        if (s1.size() > s2.size()) return false;
        CharCounter counts{};
        const auto win_len = s1.size();
        
        auto non_matching{0};
        for (const auto c : s1) {
            if (--counts[c] == -1) {
                ++non_matching;
            }
        }
        
        int l = 0;
        
        for (int r = 0; r < s2.size(); ++r) {
            if (++counts[s2[r]] == 0) {
                --non_matching;
            }

            if (r - l + 1 > win_len) {
                if (--counts[s2[l]] == -1) {
                    ++non_matching;
                }
                ++l;
            }

            if (r - l + 1 == win_len && non_matching == 0) {
                return true;
            }
        }
        
        return false;
    }
};

// fixed sliding window with counters
// track number of non matching
