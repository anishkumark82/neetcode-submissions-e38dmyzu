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
    bool canPartition(vector<int>& nums) {
        int total = accumulate(nums.begin(), nums.end(), 0);
        if(total%2 != 0)
            return false;
        int capacity = total/2;
        vector<vector<int>> memo(nums.size(),vector<int>(capacity+1, -1));
        return _dfs(0, nums, capacity, memo);
    }
};
