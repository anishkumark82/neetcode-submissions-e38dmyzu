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
        vector<bool> dp(capacity+1, false);
        dp[0] = true;
        dp[nums[0]] = true;

        for(auto r = 1; r < nums.size(); ++r)
        {
            vector<bool> newDp(capacity+1, false);
            newDp[0] = true;

            for(auto c = 1; c < capacity+1; ++c)
            {
                newDp[c] = dp[c];
                if(!newDp[c])
                    if(c >= nums[r])
                        newDp[c] = dp[c-nums[r]];

            }
            dp = std::move(newDp);
        }
        return dp.back();
    }
};
