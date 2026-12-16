class Solution {
public:
    using Size = std::size_t;
    static Size process_sequence_len(int start, auto& nums) {
        Size len{};
        int curr = start;
        while (nums.contains(curr)) {
            ++len;
            ++curr;
        }
        return len;
    }
    int longestConsecutive(vector<int>& nums) {
        std::unordered_set<int> unique(nums.begin(), nums.end());
        Size longest_len{0};

        for (const auto n : nums) {
            if (!unique.contains(n - 1)) {
                longest_len = max(process_sequence_len(n, unique), longest_len);
            }
        }
        return longest_len;
    }
};
