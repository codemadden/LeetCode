// Difficulty: Medium
// Topics: Array, Math

class Solution {
public:
    int maxAbsValExpr(vector<int>& arr1, vector<int>& arr2) {
        int n = arr1.size();
        int ans = 0;

        // Swapping the two indices lets us fix the sign of the index term.
        vector<vector<int>> signs = {
            { 1,  1},
            { 1, -1},
            {-1,  1},
            {-1, -1}
        };

        for (auto& sign : signs) {
            int maxVal = INT_MIN;
            int minVal = INT_MAX;

            for (int i = 0; i < n; i++) {
                // Use the same signed score for both ends of a pair.
                int value = sign[0] * arr1[i] + sign[1] * arr2[i] + i;

                maxVal = max(maxVal, value);
                minVal = min(minVal, value);
            }

            // The widest gap comes from the largest and smallest scores.
            ans = max(ans, maxVal - minVal);
        }

        return ans;
    }
};
