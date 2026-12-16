class Solution {
    int _dfs(int i, vector<int>& profit, vector<int>& weight, int capacity, vector<vector<int>> &dp)
    {
        if(i == profit.size())
            return 0;
        
        if(capacity == 0)
            return 0;
        
        if(dp[i][capacity] != -1)
            return dp[i][capacity];
        // skip
        int p = _dfs(i+1, profit, weight, capacity, dp);
        // include
        int newCap = capacity-weight[i];
        if(newCap >= 0)
            p = max(p, profit[i] + _dfs(i, profit, weight, newCap, dp));
        
        dp[i][capacity] = p;
        return p;
    }
public:
    int maximumProfit(vector<int>& profit, vector<int>& weight, int capacity) {
        vector<vector<int>> dp(profit.size(), vector<int>(capacity+1, -1));
        return _dfs(0, profit, weight, capacity, dp);
    }
};
