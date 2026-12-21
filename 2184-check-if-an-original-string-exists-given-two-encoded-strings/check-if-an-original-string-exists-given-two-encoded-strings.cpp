class Solution {
    int n1, n2;
    // dp[i][j][diff + 1000]: -1 = unvisited, 0 = false, 1 = true
    int dp[41][41][2001];

    bool dfs(const string& s1, const string& s2, int i, int j, int diff) {
        if (i == n1 && j == n2) {
            return diff == 0;
        }
        int& res = dp[i][j][diff + 1000];
        if (res != -1) return res;

        // If aligned and both point to letters, they must match
        if (diff == 0 && i < n1 && j < n2 && isalpha(s1[i]) && isalpha(s2[j])) {
            return res = (s1[i] == s2[j]) && dfs(s1, s2, i + 1, j + 1, 0);
        }

        // Advance s1 if it is behind (diff < 0) or aligned (diff == 0)
        if (diff <= 0 && i < n1) {
            if (isdigit(s1[i])) {
                int val = 0;
                for (int k = i; k < n1 && isdigit(s1[k]); ++k) {
                    val = val * 10 + (s1[k] - '0');
                    if (dfs(s1, s2, k + 1, j, diff + val)) {
                        return res = 1;
                    }
                }
            } else if (diff < 0) {
                // Consume 1 wildcard from s2 with the letter s1[i]
                if (dfs(s1, s2, i + 1, j, diff + 1)) {
                    return res = 1;
                }
            }
        }

        // Advance s2 if it is behind (diff > 0) or aligned (diff == 0)
        if (diff >= 0 && j < n2) {
            if (isdigit(s2[j])) {
                int val = 0;
                for (int k = j; k < n2 && isdigit(s2[k]); ++k) {
                    val = val * 10 + (s2[k] - '0');
                    if (dfs(s1, s2, i, k + 1, diff - val)) {
                        return res = 1;
                    }
                }
            } else if (diff > 0) {
                // Consume 1 wildcard from s1 with the letter s2[j]
                if (dfs(s1, s2, i, j + 1, diff - 1)) {
                    return res = 1;
                }
            }
        }

        return res = 0;
    }

public:
    bool possiblyEquals(string s1, string s2) {
        n1 = s1.size();
        n2 = s2.size();
        memset(dp, -1, sizeof(dp));
        return dfs(s1, s2, 0, 0, 0);
    }
};