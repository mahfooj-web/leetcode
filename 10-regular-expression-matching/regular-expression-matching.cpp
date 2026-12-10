class Solution {
public:
    bool isMatch(string s, string p) {
        int m = s.size(), n = p.size();

        // dp[i][j] = true if s[0..i-1] matches p[0..j-1]
        vector<vector<bool>> dp(m + 1, vector<bool>(n + 1, false));

        // Empty string matches empty pattern
        dp[0][0] = true;

        // Empty string can still match patterns like "a*", "a*b*", ".*"
        // because each "x*" can mean zero copies of x.
        for (int j = 2; j <= n; j++) {
            if (p[j - 1] == '*') dp[0][j] = dp[0][j - 2];
        }

        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (p[j - 1] == '*') {
                    // Option 1: use "x*" as ZERO copies, so skip those 2 chars
                    dp[i][j] = dp[i][j - 2];

                    // Option 2: use "x*" for ONE MORE copy, if s[i-1]
                    // matches x (or x is '.'). Then stay on the same
                    // pattern position and drop one char from s.
                    if (p[j - 2] == s[i - 1] || p[j - 2] == '.') {
                        dp[i][j] = dp[i][j] || dp[i - 1][j];
                    }
                } else {
                    // Normal char or '.': current chars must match,
                    // and the prefixes before them must match too.
                    if (p[j - 1] == s[i - 1] || p[j - 1] == '.') {
                        dp[i][j] = dp[i - 1][j - 1];
                    }
                }
            }
        }

        return dp[m][n];
    }
};