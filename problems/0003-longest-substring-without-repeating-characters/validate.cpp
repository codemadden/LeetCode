#include <cassert>
#include <iostream>

#include "solutions/solution.cpp"

static int bruteForce(const std::string& input) {
    int best = 0;
    for (std::size_t start = 0; start < input.size(); ++start) {
        std::string window;
        for (std::size_t end = start; end < input.size(); ++end) {
            if (window.find(input[end]) != std::string::npos) {
                break;
            }
            window.push_back(input[end]);
            best = std::max(best, static_cast<int>(window.size()));
        }
    }
    return best;
}

static int checkAllPrefixes(Solution& solution, std::string& input, int remaining) {
    assert(solution.lengthOfLongestSubstring(input) == bruteForce(input));
    int checked = 1;
    if (remaining > 0) {
        for (char c : std::string("ab !")) {
            input.push_back(c);
            checked += checkAllPrefixes(solution, input, remaining - 1);
            input.pop_back();
        }
    }
    return checked;
}

int main() {
    Solution solution;
    assert(solution.lengthOfLongestSubstring("abcabcbb") == 3);
    assert(solution.lengthOfLongestSubstring("bbbbb") == 1);
    assert(solution.lengthOfLongestSubstring("pwwkew") == 3);
    assert(solution.lengthOfLongestSubstring("abba") == 2);
    assert(solution.lengthOfLongestSubstring(std::string(100'000, 'x')) == 1);

    std::string input;
    int checked = checkAllPrefixes(solution, input, 6);
    std::cout << "C++: five targeted cases and " << checked
              << " brute-force comparisons passed\n";
}
