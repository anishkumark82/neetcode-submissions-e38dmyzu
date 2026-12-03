class Solution {
private:
    int _dfs(int i, vector<pair<int,int>> &cnt, int m, int n, vector<vector<vector<int>>> &dp)
    {
        if(i == cnt.size())
            return 0;
        
        // dont include current element
        if(dp[i][m][n] != -1)
            return dp[i][m][n];

        int maxCnt = _dfs(i+1, cnt, m, n, dp);
        int newM = m - cnt[i].first;
        int newN = n - cnt[i].second;
        if(newM >= 0 && newN >= 0)
            maxCnt = max(maxCnt, 1 + _dfs(i+1, cnt, newM, newN, dp));
        dp[i][m][n] = maxCnt;
        return maxCnt;
    }
public:
    int findMaxForm(vector<string>& strs, int m, int n) {
        vector<pair<int,int>>cnt(strs.size());
        vector<vector<vector<int>>> dp(strs.size(), vector<vector<int>>(m+1, vector<int>(n+1, -1)));
    
        for(int i = 0; i < strs.size(); ++i)
        {
            cnt[i].first = std::count(strs[i].begin(), strs[i].end(), '0');
            cnt[i].second = strs[i].length() - cnt[i].first;
        }
        return _dfs(0, cnt, m, n, dp);
    }
};