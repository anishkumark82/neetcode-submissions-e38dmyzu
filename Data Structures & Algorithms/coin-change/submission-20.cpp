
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
        //vector<vector<long long>> dp(n, vector<long long>(amount+1, amount+1));
        vector<long long> dp(amount+1, amount+1);
        dp[0] = 0;
        
        for(auto c = 1; c < amount+1; ++c)
            if(c >= coins[0])
                dp[c] = 1 + dp[c-coins[0]];

        for(auto r = 1; r < coins.size(); ++r)
        {
            vector<long long> newDp(amount+1, amount+1);
            newDp[0] = 0;
            for(auto c = 1; c <= amount; ++c)
            {
                // skip
                newDp[c] = dp[c];

                // include
                if(c >= coins[r])
                    newDp[c] = min(newDp[c], 1 + newDp[c-coins[r]]);
            }
            dp = std::move(newDp);
        }        
        return dp.back() > amount ? -1 : dp.back();
    }
};
