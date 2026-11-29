#include <string>
#include <unordered_map>
#include <algorithm>

class Solution {
public:
    int lengthOfLongestSubstring(const std::string& s) {
        std::unordered_map<char, int> lastSeen; // char → index
        int left = 0, maxLen = 0;

        for (int right = 0; right < (int)s.size(); ++right) {
            char c = s[right];
            if (lastSeen.count(c) && lastSeen[c] >= left) {
                // Move left pointer after the previous occurrence
                left = lastSeen[c] + 1;
            }
            lastSeen[c] = right;
            maxLen = std::max(maxLen, right - left + 1);
        }

        return maxLen;
    }
};
