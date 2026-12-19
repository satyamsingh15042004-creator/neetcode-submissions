#include <array>
#include <climits>
#include <string>
#include <string_view>

class Solution {
public:
    std::string minWindow(std::string_view s, std::string_view t) {
        if (t.empty() || s.size() < t.size()) {
            return "";
        }

        std::array<int, 128> need{};
        int required = 0;

        for (unsigned char ch : t) {
            if (need[ch] == 0) {
                ++required;
            }
            ++need[ch];
        }

        int best_len = INT_MAX;
        size_t best_start = 0;
        size_t left = 0;

        for (size_t right = 0; right < s.size(); ++right) {
            unsigned char rch = static_cast<unsigned char>(s[right]);
            --need[rch];
            if (need[rch] == 0) {
                --required;
            }

            while (required == 0) {
                size_t window_len = right - left + 1;
                if (static_cast<int>(window_len) < best_len) {
                    best_len = static_cast<int>(window_len);
                    best_start = left;
                }

                unsigned char lch = static_cast<unsigned char>(s[left]);
                ++need[lch];
                if (need[lch] > 0) {
                    ++required;
                }
                ++left;
            }
        }

        return best_len == INT_MAX ? "" : std::string(s.substr(best_start, static_cast<size_t>(best_len)));
    }
};
