// Difficulty: Medium
// Topics: Two Pointers, String, Dynamic Programming

class Solution {
public:
    int countSubstrings(string s) {
        int count = 0;
        int n = s.size();

        for (int center = 0; center < n; center++) {
            // Odd length palindromes start on a character.
            count += expandFromCenter(s, center, center);

            // Even length palindromes start in the gap to its right.
            count += expandFromCenter(s, center, center + 1);
        }

        return count;
    }

private:
    int expandFromCenter(const string& s, int left, int right) {
        int count = 0;

        // A mismatch rules out every wider substring at this center.
        while (left >= 0 && right < s.size() && s[left] == s[right]) {
            count++;
            left--;
            right++;
        }

        return count;
    }
};
