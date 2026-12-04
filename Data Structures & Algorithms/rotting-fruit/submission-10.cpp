class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {

        int fresh = 0;
        queue<pair<int,int>> Q;

        for(auto r = 0; r < grid.size(); ++r)
            for(auto c = 0; c < grid[0].size(); ++c)
            {
                if(grid[r][c] == 2)
                    Q.push({r,c});
                else if(grid[r][c] == 1)
                    fresh++;
                // do nothing
            }

        int time = 0;
        vector<vector<int>> NBRS{{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        while(!Q.empty() && fresh != 0)
        {
            int qSize = Q.size();
            for(auto i = 0; i < qSize; ++i)
            {
                auto [r, c] = Q.front();
                Q.pop();
                for(auto &N : NBRS)
                {
                    int newR = r+N[0];
                    int newC = c+N[1];
                    bool rInBounds = newR >= 0 && newR < grid.size();
                    bool cInBounds = newC >= 0 && newC < grid[0].size();
                    if(!rInBounds || !cInBounds)
                        continue;
                    
                    if(grid[newR][newC] != 1)
                        continue;

                    fresh--;
                    grid[newR][newC] = 2;
                    Q.push({newR,newC});
                }
            }
            time++;
        }
        return (fresh) ? -1 : time; 
    }
};
