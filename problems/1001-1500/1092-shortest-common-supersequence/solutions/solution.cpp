// Difficulty: Hard
// Topics: String, Dynamic Programming, Longest Common Subsequence

class Solution {
public:
    string shortestCommonSupersequence(string str1, string str2) {
        int m = str1.size();
        int n = str2.size();

        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

        // Build LCS length table
        // dp[i][j] measures the overlap of the first i and j characters.
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (str1[i - 1] == str2[j - 1]) {
                    dp[i][j] = 1 + dp[i - 1][j - 1];
                } else {
                    dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
                }
            }
        }

        // Build shortest common supersequence from dp table
        string ans;
        int i = m;
        int j = n;

        while (i > 0 && j > 0) {
            // A matching character can serve both inputs.
            if (str1[i - 1] == str2[j - 1]) {
                ans += str1[i - 1];
                i--;
                j--;
            // On a mismatch, preserve the larger overlap. Either side works on a tie.
            } else if (dp[i - 1][j] > dp[i][j - 1]) {
                ans += str1[i - 1];
                i--;
            } else {
                ans += str2[j - 1];
                j--;
            }
        }

        while (i > 0) {
            ans += str1[i - 1];
            i--;
        }

        while (j > 0) {
            ans += str2[j - 1];
            j--;
        }

        // Backtracking emitted the characters from last to first.
        reverse(ans.begin(), ans.end());
        return ans;
    }
};
