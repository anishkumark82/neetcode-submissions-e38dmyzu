class Solution {
private:
    int _dfs(int i, int j, string &s, string &t, vector<vector<int>> &dp)
    {
        if(j == t.length())
            return 1;

        if(i == s.length() || s.length() - i < t.length() - j)
            return 0;
        
        if(dp[i][j] != -1)
            return dp[i][j];

        // Case 1. i == j
        int total = 0;
        if(s[i] == t[j])
            total = _dfs(i+1, j+1, s, t, dp); 

        // Case 2. i != j (Case 1 should also do the below)
        total += _dfs(i+1, j, s, t, dp);
        dp[i][j] = total;

        return total;
    }
public:
    int numDistinct(string s, string t) {
        if(s.length() < t.length())
            return 0;

        vector<vector<int>> dp(s.length(), vector<int>(t.length(), -1));
        return _dfs(0, 0, s, t, dp);
    }
};
