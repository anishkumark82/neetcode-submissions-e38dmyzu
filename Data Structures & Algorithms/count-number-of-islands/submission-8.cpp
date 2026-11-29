class Solution {
private:
    int _dfs(vector<vector<char>> &grid, int r, int c, vector<vector<bool>> &visited)
    {
        bool rInBounds = r >= 0 && r < grid.size();
        bool cInBounds = c >= 0 && c < grid[0].size();

        if(!rInBounds || !cInBounds)
            return false;
        
        if(visited[r][c] || grid[r][c] != '1')
            return false;

        visited[r][c] = true;
        for(auto &d : ITR)
            _dfs(grid, r+d[0], c+d[1], visited);
        
        return true;
    }

public:
    int numIslands(vector<vector<char>>& grid) {
        vector<vector<bool>> visited(grid.size(), vector<bool>(grid[0].size(), false));
        int cnt = 0;
        for(auto r = 0; r < grid.size(); ++r)
            for(auto c = 0; c < grid[0].size(); ++c)
                cnt += _dfs(grid, r, c, visited);
            
        return cnt;
    }
    const vector<vector<int>> ITR{{-1,0}, {1,0}, {0,-1}, {0,1}}; 
};
