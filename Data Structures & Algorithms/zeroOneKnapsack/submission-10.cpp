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
        vector<vector<int>> memo(profit.size(), vector<int>(capacity+1, -1));

        return _dfs(0, profit, weight, capacity, memo);
    }
};
