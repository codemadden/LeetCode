#include <cassert>
#include <iostream>
#include <string>

// LeetCode supplies the unqualified string name used by the submission.
using std::string;
#include "solutions/solution.cpp"

static int bruteForce(const string& input) {
    const int size = static_cast<int>(input.size());
    int count = 0;
    for (int start = 0; start < size; ++start) {
        for (int end = start; end < size; ++end) {
            int left = start;
            int right = end;
            while (left < right && input[left] == input[right]) {
                ++left;
                --right;
            }
            count += left >= right;
        }
    }
    return count;
}

int main() {
    Solution solution;
    assert(solution.countSubstrings("a") == 1);
    assert(solution.countSubstrings("abc") == 3);
    assert(solution.countSubstrings("aaa") == 6);
    assert(solution.countSubstrings("abba") == 6);
    assert(solution.countSubstrings(string(1'000, 'a')) == 500'500);

    int checked = 0;
    for (int length = 1; length <= 8; ++length) {
        for (int mask = 0; mask < (1 << length); ++mask) {
            string input(length, 'a');
            for (int i = 0; i < length; ++i) {
                if (mask & (1 << i)) {
                    input[i] = 'b';
                }
            }
            assert(solution.countSubstrings(input) == bruteForce(input));
            ++checked;
        }
    }
    std::cout << "C++: five targeted cases and " << checked
              << " brute-force comparisons passed\n";
}
