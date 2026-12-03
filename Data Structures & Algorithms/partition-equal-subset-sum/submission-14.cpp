class Solution {
private:
    bool _dfs(int i, vector<int>& nums, int capacity, vector<vector<int>> &memo)
    {
        if(capacity == 0)
            return true;

        if(i == nums.size())
            return false;
        
        if(memo[i][capacity] != -1)
            return (memo[i][capacity]);

        // without including the current element
        bool ret = _dfs(i+1, nums, capacity, memo);
        if(!ret)
        {
            int newCap = capacity-nums[i];
            if(newCap >= 0)
                ret = _dfs(i+1, nums, newCap, memo);
        }
        memo[i][capacity] = ret; 
        return ret;
    }
public:
// nums=[1,2,3,4]
    bool canPartition(vector<int>& nums) {
        int total = accumulate(nums.begin(), nums.end(), 0); // 10
        if(total%2 != 0) 
            return false;
        int capacity = total/2; // 5
        //vector<vector<int>> memo(nums.size(),vector<int>(capacity+1, -1));
        vector<vector<bool>> dp(nums.size(),vector<bool>(capacity+1, false));
        //return _dfs(0, nums, capacity, memo);
        for(auto r = 0; r < nums.size(); ++r)
            dp[r][0] = true;
        // nums[0] <= capacity
        dp[0][nums[0]] = true;


        for(auto r = 1; r < nums.size(); ++r)
            for(auto c = 1; c < capacity+1; ++c)
            {
                dp[r][c] = dp[r-1][c];
                if(!dp[r][c])
                {
                    if(c >= nums[r])
                        dp[r][c] = dp[r-1][c-nums[r]];
                }

            }
        return dp.back().back();
    }
};
