#include <algorithm>
#include <climits>
#include <vector>

class Solution {
public:
    double findMedianSortedArrays(const std::vector<int>& nums1, const std::vector<int>& nums2) {
        if (nums1.size() > nums2.size()) {
            return findMedianSortedArrays(nums2, nums1);
        }

        const int m = static_cast<int>(nums1.size());
        const int n = static_cast<int>(nums2.size());
        const int half = (m + n + 1) / 2;

        int low = 0;
        int high = m;

        while (low <= high) {
            int i = low + (high - low) / 2;
            int j = half - i;

            int a_left = (i == 0) ? INT_MIN : nums1[i - 1];
            int a_right = (i == m) ? INT_MAX : nums1[i];
            int b_left = (j == 0) ? INT_MIN : nums2[j - 1];
            int b_right = (j == n) ? INT_MAX : nums2[j];

            if (a_left <= b_right && b_left <= a_right) {
                int max_left = std::max(a_left, b_left);
                if (((m + n) & 1) == 1) {
                    return static_cast<double>(max_left);
                }
                int min_right = std::min(a_right, b_right);
                return (static_cast<double>(max_left) + static_cast<double>(min_right)) / 2.0;
            } else if (a_left > b_right) {
                high = i - 1;
            } else {
                low = i + 1;
            }
        }

        return 0.0;
    }
};
