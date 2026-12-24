class Solution {
    /*
private:
    int _dfs(int i, int j, string& w1, string &w2, vector<vector<int>> &dp)
    {
        if(i == w1.length() && j == w2.length())
            return 0;
        
        if(i == w1.length())
            return w2.length() - j;
        
        if(j == w2.length())
            return w1.length() - i;
        
        if(dp[i][j] != -1)
            return dp[i][j];

        if(w1[i] == w2[j])
            dp[i][j] = _dfs(i+1, j+1, w1, w2, dp);
        else
            // 3 options 
            // Case 1: Insert, Case 2: Delete, Case 3: Replace
            dp[i][j] = 1 + min(min(_dfs(i, j+1, w1, w2, dp), 
                            _dfs(i+1, j, w1, w2, dp)),
                                    _dfs(i+1, j+1, w1, w2, dp)); 
        
        return dp[i][j];
    }
    */
public:
    int minDistance(string word1, string word2) {
        //vector<vector<int>> dp(word1.size(), vector<int>(word2.size(), -1));
        //return _dfs(0, 0, word1, word2, dp);
/*
        int n = word1.size()+1;
        int m = word2.size()+1;
        vector<vector<int>> dp(n,vector<int>(m, 0));
        for(auto c = 1; c < m; ++c)
            dp[0][c] = c;

        for(auto r = 1; r < n; ++r)
            dp[r][0] = r;
        
        for(auto r = 1; r < n; ++r)
            for(auto c = 1; c < m; ++c)
            {
                if(word1[r-1] == word2[c-1])
                    dp[r][c] = dp[r-1][c-1];
                else
                {
                    int replace = 1 + dp[r-1][c-1]; // replacing
                    int del = 1 + dp[r-1][c];
                    int ins = 1 + dp[r][c-1];
                    dp[r][c] = min(min(replace, del), ins); 
                }
            }
        return dp.back().back();
*/        
        int n = word1.size()+1;
        int m = word2.size()+1;
        vector<int> dp(m, 0);
        for(auto c = 1; c < m; ++c)
            dp[c] = c;

        for(auto r = 1; r < n; ++r)
        {
            vector<int> newDp(m, 0);
            newDp[0] = r;
            for(auto c = 1; c < m; ++c)
            {
                if(word1[r-1] == word2[c-1])
                    newDp[c] = dp[c-1];
                else
                {
                    int replace = 1 + dp[c-1]; // replacing
                    int del = 1 + dp[c];
                    int ins = 1 + newDp[c-1];
                    newDp[c] = min(min(replace, del), ins); 
                }
            }
            dp = std::move(newDp);
        }
        return dp.back();

    }
};
