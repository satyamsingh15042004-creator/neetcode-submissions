#include <deque>
#include <vector>

class Solution {
public:
    std::vector<int> maxSlidingWindow(const std::vector<int>& nums, int k) {
        const int n = static_cast<int>(nums.size());
        if (n == 0 || k <= 0) {
            return {};
        }

        std::vector<int> result;
        result.reserve(static_cast<size_t>(n - k + 1));

        std::deque<int> dq; // indices of elements in decreasing value order

        for (int i = 0; i < n; ++i) {
            // 1. Remove elements outside the current window [i - k + 1, i]
            if (!dq.empty() && dq.front() <= i - k) {
                dq.pop_front();
            }

            // 2. Drop smaller elements that are dominated by nums[i]
            while (!dq.empty() && nums[dq.back()] <= nums[i]) {
                dq.pop_back();
            }

            dq.push_back(i);

            // 3. Record window maximum once the first full window is formed
            if (i >= k - 1) {
                result.push_back(nums[dq.front()]);
            }
        }

        return result;
    }
};