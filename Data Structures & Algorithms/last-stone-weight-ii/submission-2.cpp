class Solution {
private:
    int _dfs(int i, int total, vector<int>& stones, int stoneSum, int target, vector<vector<int>> &dp)
    {
        if(i == stones.size() || total >= target)
            return abs(total - (stoneSum-total));

        if(dp[i][total] != -1)
            return dp[i][total];
        
        int skip = _dfs(i+1, total, stones, stoneSum, target, dp);
        int include = _dfs(i+1, total+stones[i], stones, stoneSum, target, dp);
        dp[i][total] = min(skip, include);
        return dp[i][total];
    }
public:
    int lastStoneWeightII(vector<int>& stones) {
        int stoneSum = accumulate(stones.begin(), stones.end(), 0);
        int target = (stoneSum+1)/2;
        vector<vector<int>> dp(stones.size(), vector<int>(target+1, -1));
        return _dfs(0, 0, stones, stoneSum, target, dp);
    }
};