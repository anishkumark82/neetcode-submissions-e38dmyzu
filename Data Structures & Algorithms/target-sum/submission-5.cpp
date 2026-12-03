class Solution {
private:
    int _dfs(int i, vector<int> &nums, int val, int target, vector<vector<int>> &dp, int total)
    {
        if(i == nums.size())
            return (target == val)? 1 : 0;
        
        if(dp[i][val+total] != -1001)
            return dp[i][val+total];

        // 2 options
        int sumWays = _dfs(i+1, nums, val-nums[i], target, dp, total);
        sumWays += _dfs(i+1, nums, val+nums[i], target, dp, total);
        dp[i][val+total] = sumWays;
        return sumWays;
    }
public:
    int findTargetSumWays(vector<int>& nums, int target) {
        int total = std::accumulate(nums.begin(), nums.end(), 0);
        vector<vector<int>> dp(nums.size(), vector<int>(2*total + 1, -1001));
        return _dfs(0, nums, 0, target, dp, total);
    }
};
