#include <algorithm>
#include <cassert>
#include <climits>
#include <cstdlib>
#include <iostream>
#include <vector>

// Supply the standard-library names used by the LeetCode submission.
using std::max;
using std::min;
using std::vector;
#include "solutions/solution.cpp"

static int bruteForce(const vector<int>& first, const vector<int>& second) {
    int best = 0;
    for (int j = 0; j < static_cast<int>(first.size()); ++j) {
        for (int i = 0; i < j; ++i) {
            int score = std::abs(first[i] - first[j]) +
                        std::abs(second[i] - second[j]) + (j - i);
            best = max(best, score);
        }
    }
    return best;
}

static void check(vector<int> first, vector<int> second, int expected) {
    Solution solution;
    assert(solution.maxAbsValExpr(first, second) == expected);
}

int main() {
    check({1, 2, 3, 4}, {-1, 4, 5, 6}, 13);
    check({1, -2, -5, 0, 10}, {0, -2, -1, -7, -4}, 20);
    check({7, 7, 7}, {-2, -2, -2}, 2);

    vector<int> extremes(40'000, -1'000'000);
    extremes.back() = 1'000'000;
    check(extremes, extremes, 4'039'999);

    int checked = 0;
    for (int length = 2; length <= 3; ++length) {
        int assignments = length == 2 ? 81 : 729;
        for (int assignment = 0; assignment < assignments; ++assignment) {
            vector<int> first(length);
            vector<int> second(length);
            int digits = assignment;
            // Use one base-three digit for each element of the two arrays.
            for (int i = 0; i < length; ++i) {
                first[i] = digits % 3 - 1;
                digits /= 3;
                second[i] = digits % 3 - 1;
                digits /= 3;
            }
            check(first, second, bruteForce(first, second));
            ++checked;
        }
    }
    std::cout << "C++: four targeted cases and " << checked
              << " brute-force comparisons passed\n";
}
