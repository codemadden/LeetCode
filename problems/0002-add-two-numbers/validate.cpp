#include <cassert>
#include <iostream>
#include <vector>

// LeetCode supplies this type when compiling the submission.
struct ListNode {
    int val;
    ListNode* next;

    explicit ListNode(int value) : val(value), next(nullptr) {}
};

#include "solutions/solution.cpp"

static std::vector<ListNode> makeList(const std::vector<int>& digits) {
    std::vector<ListNode> nodes(digits.begin(), digits.end());
    for (std::size_t i = 1; i < nodes.size(); ++i) {
        nodes[i - 1].next = &nodes[i];
    }
    return nodes;
}

static void check(const std::vector<int>& first, const std::vector<int>& second,
                  const std::vector<int>& expected) {
    auto left = makeList(first);
    auto right = makeList(second);
    Solution solution;
    ListNode* result = solution.addTwoNumbers(left.data(), right.data());

    for (int digit : expected) {
        assert(result && result->val == digit);
        ListNode* next = result->next;
        delete result;
        result = next;
    }
    assert(result == nullptr);
}

int main() {
    check({2, 4, 3}, {5, 6, 4}, {7, 0, 8});
    check({0}, {0}, {0});
    check({9, 9, 9, 9, 9, 9, 9}, {9, 9, 9, 9}, {8, 9, 9, 9, 0, 0, 0, 1});
    check({9, 9}, {1}, {0, 0, 1});
    check({2}, {3, 4}, {5, 4});

    std::vector<int> maxLengthSum(100, 0);
    maxLengthSum.push_back(1);
    check(std::vector<int>(100, 9), {1}, maxLengthSum);

    std::cout << "C++: six cases passed\n";
}
