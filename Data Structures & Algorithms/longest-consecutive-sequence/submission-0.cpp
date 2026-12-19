#include <algorithm>
#include <vector>
#include <unordered_set>

class Solution {
public:
    int longestConsecutive(const std::vector<int>& nums) {
        if (nums.empty()) {
            return 0;
        }

        std::unordered_set<int> seen;
        seen.reserve(nums.size() * 2);
        seen.insert(nums.begin(), nums.end());

        int longest = 0;

        for (int num : seen) {
            // Only start from the beginning of a sequence
            if (seen.find(num - 1) == seen.end()) {
                int current = num;
                int streak = 1;

                while (seen.find(current + 1) != seen.end()) {
                    ++current;
                    ++streak;
                }

                longest = std::max(longest, streak);
            }
        }

        return longest;
    }
};