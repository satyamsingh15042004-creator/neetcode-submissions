#include <vector>

class Solution {
public:
    std::vector<int> productExceptSelf(const std::vector<int>& nums) {
        const int n = static_cast<int>(nums.size());
        std::vector<int> answer(n, 1);

        // Pass 1: prefix products (product of elements strictly to the left)
        int prefix = 1;
        for (int i = 0; i < n; ++i) {
            answer[i] = prefix;
            prefix *= nums[i];
        }

        // Pass 2: multiply by suffix products (strictly to the right)
        int suffix = 1;
        for (int i = n - 1; i >= 0; --i) {
            answer[i] *= suffix;
            suffix *= nums[i];
        }

        return answer;
    }
};