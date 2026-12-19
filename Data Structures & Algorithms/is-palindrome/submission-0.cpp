#include <cctype>
#include <string>
#include <string_view>

class Solution {
public:
    bool isPalindrome(std::string_view s) {
        size_t left = 0;
        size_t right = s.size();

        while (left < right) {
            unsigned char cl = static_cast<unsigned char>(s[left]);
            unsigned char cr = static_cast<unsigned char>(s[right - 1]);

            if (!std::isalnum(cl)) {
                ++left;
                continue;
            }
            if (!std::isalnum(cr)) {
                --right;
                continue;
            }

            if (std::tolower(cl) != std::tolower(cr)) {
                return false;
            }

            ++left;
            --right;
        }

        return true;
    }
};