class Solution {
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
public:
    int minDistance(string word1, string word2) {
        vector<vector<int>> dp(word1.size(), vector<int>(word2.size(), -1));
        return _dfs(0, 0, word1, word2, dp);
    }
};
