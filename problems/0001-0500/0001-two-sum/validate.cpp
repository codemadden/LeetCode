#include <algorithm>
#include <cassert>
#include <iostream>

#include "solutions/solution.cpp"

static void check(std::vector<int> nums, int target, const std::vector<int>& expected) {
    auto result = Solution().twoSum(nums, target);
    std::sort(result.begin(), result.end());
    assert(result == expected);
}

int main() {
    check({2, 7, 11, 15}, 9, {0, 1});
    check({3, 2, 4}, 6, {1, 2});
    check({3, 3}, 6, {0, 1});
    check({-8, -3, 4, 10}, -11, {0, 1});
    check({1'000'000'000, -1'000'000'000, 0}, -1'000'000'000, {1, 2});
    std::cout << "C++: five cases passed\n";
}
