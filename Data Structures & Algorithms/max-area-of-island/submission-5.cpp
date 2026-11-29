class Solution {
private:
    int _dfs(vector<vector<int>> &grid, int r, int c, vector<vector<bool>>& visited)
    {
        bool rInBounds = r >= 0 && r < grid.size();
        bool cInBounds = c >= 0 && c < grid[0].size();        
        if(!rInBounds || !cInBounds)
            return 0;
        if(visited[r][c] || grid[r][c] != 1)
            return 0;
        
        visited[r][c] = true;
        int area = 1;
        for(auto &d : ITR)
            area += _dfs(grid, r+d[0], c+d[1], visited);
        
        return area;
    }
public:
    int maxAreaOfIsland(vector<vector<int>>& grid) {
        int maxArea = 0;
        vector<vector<bool>> visited(grid.size(), vector<bool>(grid[0].size(), false));

        for(auto r = 0; r < grid.size(); ++r)
            for(auto c = 0; c < grid[0].size(); ++c)
                maxArea = max(_dfs(grid, r, c, visited), maxArea);
        return maxArea;
    }
    const vector<vector<int>> ITR{{-1,0}, {1,0}, {0,-1}, {0,1}};
};
