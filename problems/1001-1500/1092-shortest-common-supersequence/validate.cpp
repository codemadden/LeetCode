#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

using std::max;
using std::reverse;
using std::string;
using std::vector;
#include "solutions/solution.cpp"

static bool isSubsequence(std::string_view needle, std::string_view haystack) {
    for (char character : haystack) {
        if (!needle.empty() && needle.front() == character) {
            needle.remove_prefix(1);
        }
    }
    return needle.empty();
}

// Try emitting the next character of either input and consume it from both
// whenever it matches. This direct search is only for short inputs.
static std::size_t shortestLength(std::string_view first, std::string_view second) {
    if (first.empty() || second.empty()) {
        return first.size() + second.size();
    }
    if (first.front() == second.front()) {
        return 1 + shortestLength(first.substr(1), second.substr(1));
    }
    return 1 + std::min(shortestLength(first.substr(1), second),
                        shortestLength(first, second.substr(1)));
}

static void check(const string& first, const string& second, std::size_t length) {
    Solution solution;
    const string result = solution.shortestCommonSupersequence(first, second);
    assert(isSubsequence(first, result));
    assert(isSubsequence(second, result));
    assert(result.size() == length);
}

int main() {
    check("abac", "cab", 5);
    check("aaaaaaaa", "aaaaaaaa", 8);
    check("ab", "ba", 3);
    check(string(1'000, 'a'), string(1'000, 'a'), 1'000);
    check(string(1'000, 'a'), string(1'000, 'b'), 2'000);

    vector<string> inputs;
    for (int length = 1; length <= 4; ++length) {
        for (int mask = 0; mask < (1 << length); ++mask) {
            string input(length, 'a');
            for (int i = 0; i < length; ++i) {
                if (mask & (1 << i)) {
                    input[i] = 'b';
                }
            }
            inputs.push_back(input);
        }
    }

    for (const string& first : inputs) {
        for (const string& second : inputs) {
            check(first, second, shortestLength(first, second));
        }
    }
    std::cout << "C++: five targeted cases and " << inputs.size() * inputs.size()
              << " reference comparisons passed\n";
}
