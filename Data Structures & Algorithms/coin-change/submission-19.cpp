
class Solution {
private:
    int _dfs(int i, vector<int> &coins, long long cur, int amount, vector<vector<long long>> &dp)
    {
        if(cur == amount)
            return 0;
        
        if(i == coins.size())
            return amount + 1;
        
        if(dp[i][cur] != -1)
            return dp[i][cur];

        // skip
        int minCoins = _dfs(i+1, coins, cur, amount, dp);
        
        // include
        long long newCur = cur + coins[i];
        if(newCur <= amount)
            minCoins = min(minCoins, 1 + _dfs(i, coins, newCur, amount, dp));
        
        dp[i][cur] = minCoins;

        return minCoins;
    }
public:
    int coinChange(vector<int>& coins, int amount) {
        int n = coins.size();
        vector<vector<long long>> dp(n, vector<long long>(amount+1, amount+1));
        for(auto r = 0; r < n; ++r)
            dp[r][0] = 0;
        
        for(auto c = 1; c < amount+1; ++c)
            if(c >= coins[0])
                dp[0][c] = 1 + dp[0][c-coins[0]];

        for(auto r = 1; r < coins.size(); ++r)
            for(auto c = 1; c <= amount; ++c)
            {
                // skip
                dp[r][c] = dp[r-1][c];

                // include
                if(c >= coins[r])
                    dp[r][c] = min(dp[r][c], 1 + dp[r][c-coins[r]]);
            }
        
        return dp.back().back() > amount ? -1 : dp.back().back();
    }
};
