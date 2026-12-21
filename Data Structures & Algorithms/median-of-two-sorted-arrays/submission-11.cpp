#include <ranges>
#include <print>

namespace rg = std::ranges;
class Solution {
public:
    static constexpr auto inf = std::numeric_limits<int>::max();
    
    static constexpr int generate_half(auto&& n1, auto&& n2) {
        auto total = n1.size() + n2.size();
        return total / 2;
    }
    static constexpr int safe_index(const int idx, auto&& nums) {
        if (idx < 0) return -inf;
        if (idx >= nums.size()) return inf;
        return nums[idx];
    }
    
    static int generate_validity(int idx, int idx2, auto&& n1, auto&& n2) {
        const auto a = safe_index(idx, n1);
        const auto b = safe_index(idx2,n2);
        
        const auto A = safe_index(idx+1,n1);
        const auto B = safe_index(idx2+1,n2);
        
        // shrink case
        if (a > B) {
            return -1;
        }
        // grow case
        if (b > A) {
            return 1;
        }
        return 0;
    }
    
    static std::pair<int,int> binary_search(auto&& n1, auto&& n2) {
        const auto half = generate_half(n1,n2);
        int bl{0}, br{(int)half};
        
        while (bl < br) {
            auto mid = bl + (br - bl) / 2;
            const auto sm = half - mid - 2;
            auto size_cmp = generate_validity(mid, sm, n1,n2);
            
            if (size_cmp == -1) {
                br = mid;
            }
            else if (size_cmp == 1) {
                bl = mid + 1;
            }
            else {
                return {mid, sm};
            }
        }
        return {bl, half - bl - 2};
    }
    static double handle_single(auto&& nums1) {
        if (nums1.size() == 1) return nums1.front();
        auto half = nums1.size() / 2;
        return (nums1.size() & 0b1) == 1 ? nums1[half] : (nums1[half] + nums1[half-1]) / 2.0;
    }
    
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        if (nums1.size() < nums2.size()) {
            std::swap(nums1, nums2);
        }
        
        if (nums2.empty()) {
            return handle_single(nums1);
        }
        
        const auto odd = ((nums1.size() + nums2.size()) & 0b1) == 1;
        const auto [mid, sm] = binary_search(nums1,nums2);
        // std::println("{} {}", mid, sm);
        
        if (odd) {
            return std::min(safe_index(mid+1,nums1), safe_index(sm+1, nums2));
        }
        else {
            auto a = std::max(safe_index(mid, nums1), safe_index(sm, nums2));
            auto b = std::min(safe_index(mid+1, nums1), safe_index(sm+1, nums2));
            return static_cast<double>(a + b) / 2;
        }
        
    }
};
