class Solution {
    // Input: days = [1,4,6,7,8,20], costs = [2,7,15]
    int _dfs(int i, vector<int>& days, vector<int>& cost, vector<int> &dp)
    {
        if(i == days.size())
            return 0;
        
        if(dp[i] != -1)
            return dp[i];

        // Can take either 1/7/30 day pass
        int minCost = INT_MAX;
        for(auto j = 0; j < 3; ++j)
        {
            int coverage = days[i] + duration[j] - 1;
            int k = i;
            for(; k < days.size(); ++k)
                if(days[k] > coverage)
                    break;
            
            minCost = min(minCost, cost[j] + _dfs(k, days, cost, dp));
        }
        dp[i] = minCost;
        return minCost;
    }
public:
    int mincostTickets(vector<int>& days, vector<int>& costs) {
        vector<int> dp(days.size()+1, -1);
        return _dfs(0, days, costs, dp);

    }
    const vector<int> duration{1,7,30};
};
