class Solution {
    int _dfs(int i, int j, string& t1, string& t2, vector<vector<int>> &dp)
    {
        if(i == t1.size() || j == t2.size())
            return 0;
        if(dp[i][j] != -1)
            return dp[i][j];

        // i & j character match
        int lcs = 0;
        if(t1[i] == t2[j])
            lcs = 1 + _dfs(i+1, j+1, t1, t2, dp);
        // i & j dont match
        else
            lcs = max(_dfs(i+1, j, t1, t2, dp), _dfs(i, j+1, t1, t2, dp));
        dp[i][j] = lcs;
        return lcs;
    }
public:
    int longestCommonSubsequence(string text1, string text2) {
        vector<vector<int>> dp(text1.size(), vector<int>(text2.size(), -1));
        return _dfs(0, 0, text1, text2, dp);
    }
};
