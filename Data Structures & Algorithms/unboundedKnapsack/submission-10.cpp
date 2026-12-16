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
        int n = profit.size();
        //vector<vector<int>> dp(n, vector<int>(capacity+1, 0));
        vector<int> dp(capacity+1, 0);
        for(auto c = 1; c <= capacity; ++c)
            if(c >= weight[0])
                dp[c] = profit[0] + dp[c-weight[0]];
    
        for(auto r = 1; r < n; ++r)
        {
            vector<int> newDp(capacity+1, 0);
            for(auto c = 1; c <= capacity; ++c)
            {
                int skip = dp[c];
                int include = 0;
                if(c >= weight[r])
                    include = profit[r] + newDp[c-weight[r]];
                newDp[c] = max(skip, include);
            }
            dp = std::move(newDp);
        }
        return dp.back();
    }
};
