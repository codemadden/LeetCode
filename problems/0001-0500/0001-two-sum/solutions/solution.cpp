// Difficulty: Easy
// Topics: Array, Hash Table

#include <vector>
#include <unordered_map>
using namespace std;

class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        unordered_map<int, int> seen; // value -> index
        for (int i = 0; i < nums.size(); i++) {
            // Look only at earlier indices so this element can't match itself.
            int complement = target - nums[i];
            // Check first because operator[] would insert a missing key.
            if (seen.count(complement)) {
                return { seen[complement], i };
            }
            seen[nums[i]] = i;
        }
        return {}; // never reached, since exactly one solution exists
    }
};
