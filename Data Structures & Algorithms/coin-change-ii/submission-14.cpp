class Solution {
public:
    int _dfs(int i, int amt, vector<int>& coins, vector<vector<int>> &dp)
    {
        if(amt == 0)
            return 1;
        if(i == coins.size())
            return 0;
        
        if(dp[i][amt] != -1)
            return dp[i][amt];
        
        // skip
        int cnt = _dfs(i+1, amt, coins, dp);
        // include
        int newAmt = amt - coins[i];
        if(newAmt >= 0)
            cnt += _dfs(i, newAmt, coins, dp);
        dp[i][amt] = cnt;
        return cnt;
    }
    int change(int amount, vector<int>& coins) {
        //vector<vector<int>> dp(coins.size(), vector<int>(amount+1, -1));
        //return _dfs(0, amount, coins, dp);
        //vector<vector<int>> dp(coins.size(), vector<int>(amount+1, 0));
        vector<int> dp(amount+1, 0);
        dp[0] = 1;
        
        for(auto c = 1; c <= amount; ++c)
            if(c >= coins[0])
                dp[c] = dp[c-coins[0]];
            
        for(auto r = 1; r < coins.size(); ++r)
        {
            vector<int> newDp(amount+1, 0);
            newDp[0] = 1;
            for(auto c = 1; c <= amount; ++c)
            {
                // skip
                newDp[c] = dp[c];
                // include
                if(c >= coins[r])
                    newDp[c] += newDp[c-coins[r]];
            }
            dp = std::move(newDp);
        }
        return dp.back();
    }
};
