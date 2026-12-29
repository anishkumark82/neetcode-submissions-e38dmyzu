

class Solution {
private:
/*
    int _dfs(int i, int j, string& s1, string& s2, vector<vector<int>> &dp)
    {
        if(i == s1.size())
            return 0;
        if(j == s2.size())
            return 0;
        
        if(dp[i][j] != -1)
            return dp[i][j];

        int maxLen = 0;
        if(s1[i] == s2[j])
            maxLen = 1 + _dfs(i+1, j+1, s1, s2, dp);
        else
        {
            // increase i by 1
            maxLen = _dfs(i+1, j, s1, s2, dp);

            // increase j by 1
            maxLen = max(maxLen, _dfs(i, j+1, s1, s2, dp));
        }
        dp[i][j] = maxLen;
        return maxLen;
    }
*/
    int lcs(string &s1, string &s2)
    {
        //vector<vector<int>> dp(s1.length(), vector<int>(s2.length(), -1));
        //return _dfs(0, 0, s1, s2, dp);
        /*
        int n = s1.length()+1;
        vector<vector<int>> dp(n, vector<int>(n, 0));
        for(auto r = 1; r < n; ++r)
            for(auto c = 1; c < n; ++c)
            {
                if(s1[r-1] == s2[c-1])
                    dp[r][c] = 1 + dp[r-1][c-1];
                else
                    dp[r][c] = max(dp[r-1][c], dp[r][c-1]);
            }
        return dp.back().back();
        */
        int n = s1.length()+1;
        vector<int> dp(n, 0);
        for(auto r = 1; r < n; ++r)
        {
            vector<int> newDp(n, 0);
            for(auto c = 1; c < n; ++c)
            {
                if(s1[r-1] == s2[c-1])
                    newDp[c] = 1 + dp[c-1];
                else
                    newDp[c] = max(dp[c], newDp[c-1]);
            }
            dp = std::move(newDp);
        }
        return dp.back();
    }
public:
    int longestPalindromeSubseq(string s) {
        string rev{s.rbegin(), s.rend()};
        return lcs(s, rev);
    }
};