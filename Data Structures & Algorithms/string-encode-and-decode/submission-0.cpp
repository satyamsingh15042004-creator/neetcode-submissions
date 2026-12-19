#include <cctype>
#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

class Solution {
public:
    std::string encode(const std::vector<std::string>& strs) {
        size_t total_reserve = 0;
        for (const std::string& s : strs) {
            total_reserve += s.size() + 4;
        }

        std::string encoded;
        encoded.reserve(total_reserve);

        for (const std::string& s : strs) {
            encoded += std::to_string(s.size());
            encoded.push_back('#');
            encoded.append(s);
        }
        return encoded;
    }

    std::vector<std::string> decode(std::string_view s) {
        std::vector<std::string> decoded;
        decoded.reserve(s.size() / 8 + 1);

        size_t i = 0;
        const size_t n = s.size();

        while (i < n) {
            size_t len = 0;
            while (i < n && std::isdigit(static_cast<unsigned char>(s[i]))) {
                len = len * 10 + static_cast<size_t>(s[i] - '0');
                ++i;
            }

            if (i >= n || s[i] != '#') {
                break;
            }
            ++i;

            if (i + len > n) {
                break;
            }

            decoded.emplace_back(s.substr(i, len));
            i += len;
        }

        return decoded;
    }
};