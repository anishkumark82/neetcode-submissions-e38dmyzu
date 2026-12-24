class Solution {

    // s1="aaaa"
    // s2="bbbb"
    // s3="aabbbbaa"
private:
    bool _dfs(int i, int j, string& s1, string& s2, string& s3, vector<vector<int>> &dp)
    {
        if(i+j == s3.size())
            return true;

        if(dp[i][j] != -1)
            return (dp[i][j]);

        bool found = false;
        if(i != s1.size() && s1[i] == s3[i+j])
            found = _dfs(i+1, j, s1, s2, s3, dp);
        if(!found && j != s2.size() && s2[j] == s3[i+j])    
            found = _dfs(i, j+1, s1, s2, s3, dp);

        dp[i][j] = found;
        return found;
    }
public:
    bool isInterleave(string s1, string s2, string s3) {
        vector<vector<int>> dp(s1.size()+1, vector<int>(s2.size()+1, -1));
        if(s1.length() + s2.length() != s3.length())
            return false;
        return _dfs(0, 0, s1, s2, s3, dp);
    }
};
