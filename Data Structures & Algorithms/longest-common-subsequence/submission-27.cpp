class Solution {
    /*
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
    }*/
public:
    int longestCommonSubsequence(string text1, string text2) {
        //vector<vector<int>> dp(text1.size(), vector<int>(text2.size(), -1));
        //return _dfs(0, 0, text1, text2, dp);
        /*
        int n = text1.size()+1;
        int m = text2.size()+1;
        vector<vector<int>> dp(n, vector<int>(m, 0));
        for(auto r = 1; r < n; ++r)
            for(auto c = 1; c < m; ++c)
            {
                // if i == j
                if(text1[r-1] == text2[c-1])
                    dp[r][c] = 1 + dp[r-1][c-1];
                else
                    dp[r][c] = max(dp[r-1][c], dp[r][c-1]);
            }
        return dp.back().back();
            */
        int n = text1.size()+1;
        int m = text2.size()+1;
        if(m > n)
            return longestCommonSubsequence(text2, text1);
        vector<int> dp(m, 0);
        
        for(auto r = 1; r < n; ++r)
        {
            vector<int> newDp(m, 0);
            for(auto c = 1; c < m; ++c)
            {
                // if i == j
                if(text1[r-1] == text2[c-1])
                    newDp[c] = 1 + dp[c-1];
                else
                    newDp[c] = max(dp[c], newDp[c-1]);
            }
            dp = std::move(newDp);
        }
        return dp.back();
    }
};
