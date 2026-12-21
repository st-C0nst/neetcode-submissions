class Solution {
public:
struct CharCounter {
    auto& operator[](unsigned char c) {
        return counts[c-fc];
    }

    private:
    static constexpr auto fc = 'A';
    static constexpr auto lc = 'z';
    static constexpr auto num_chars = lc - fc + 1;
    array<int, num_chars> counts{};
};
    static constexpr pair<int,CharCounter> make_char_conditions(std::string_view str) {
        CharCounter counts{};
        int unique_chars{0};
        for (const auto c : str) {
            if (--counts[c] == -1) {
                ++unique_chars;
            }
        }
        return {unique_chars, counts};
    }
    string minWindow(string s, string t) {
        // if (s.size() < t.size()) {
        //     std::swap(s,t);
        // }
        auto [missing, counts] = make_char_conditions(t);
        int l = 0;
        auto min_len{std::numeric_limits<int>::max()};
        auto idx{-1};
        for (int r = 0; r < s.size(); ++r) {
            if (++counts[s[r]] == 0) {
                --missing;
            }
            

            while (missing == 0) {
                if (r - l + 1 < min_len) {
                    min_len = r - l + 1;
                    idx = l;
                }
                
                if (--counts[s[l]] == -1) {
                    ++missing;
                }
                ++l;
            }
        }
        
        return idx == -1 ? "" : s.substr(idx, min_len);
    }
};
