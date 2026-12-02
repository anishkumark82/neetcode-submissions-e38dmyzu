class Solution {
private:
    int _dfs(int i, vector<int>& profit, vector<int>& weight, int capacity, vector<vector<int>> &memo)
    {
        if(i == profit.size())
            return 0;
        
        if(capacity == 0)
            return 0;
        
        if(memo[i][capacity] != -1)
            return memo[i][capacity];
        
        // not to include current element
        int maxVal = _dfs(i+1, profit, weight, capacity, memo);

        // include current element
        int newCap = capacity-weight[i];
        if(newCap >= 0)
            maxVal = max(maxVal, profit[i] + _dfs(i+1, profit, weight, newCap, memo));

        memo[i][capacity] = maxVal;
        return maxVal;
    }    
public:
    int maximumProfit(vector<int>& profit, vector<int>& weight, int capacity) {
        //vector<vector<int>> memo(profit.size(), vector<int>(capacity+1, -1));
        int n = profit.size();
        int m = capacity+1;
        //vector<vector<int>> dp(n, vector<int>(m, 0));
        vector<int> dp(m, 0);

        for(auto c = 1; c <= capacity; ++c)
            if(c >= weight[0])
                dp[c] = profit[0];
            
        for(auto r = 1; r < n; ++r)
        {
            vector<int> newDp(m, 0);
            for(auto c = 1; c < m; ++c)
            {
                int skip = dp[c];
                int include = 0;
                if(c >= weight[r])
                    include = profit[r] + dp[c-weight[r]];
                newDp[c] = max(skip, include);
            }
            swap(dp, newDp);
        }
        return dp.back();
        //return _dfs(0, profit, weight, capacity, memo);
    }
};
