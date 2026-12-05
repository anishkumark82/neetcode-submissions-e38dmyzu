struct PairHash{
    size_t operator()(const pair<int,int> &p) const noexcept
    {
        auto h1 = std::hash<int>{}(p.first);
        auto h2 = std::hash<int>{}(p.second);
        return h1^h2;
    }
};
class Solution {
private:
    void _dfs(int r, int c, vector<vector<int>> &heights, unordered_set<pair<int,int>, PairHash> &visited, int prev = -1)
    {
        // Boundary check
        bool rInBounds = r >= 0 && r < heights.size();
        bool cInBounds = c >= 0 && c < heights[0].size();
        if(!rInBounds || !cInBounds)
            return;
        // Visited check
        if(visited.count({r,c}))
            return;
        // Height < prev
        if(heights[r][c] < prev)
            return;

        visited.insert({r,c});
        const vector<vector<int>> NBRS = {{-1,0}, {1, 0}, {0,-1}, {0, 1}};
        for(auto &N : NBRS)
            _dfs(r+N[0], c+N[1], heights, visited, heights[r][c]);
    }
public:
    vector<vector<int>> pacificAtlantic(vector<vector<int>>& heights) {
        unordered_set<pair<int,int>, PairHash> pFlow;
        unordered_set<pair<int,int>, PairHash> aFlow;
        int rMax = heights.size();
        int cMax = heights[0].size();

        // Pacific Flow
        for(auto c = 0; c < cMax; ++c)
        {
            if(pFlow.count({0,c})) // visited
                continue;
            
            _dfs(0, c, heights, pFlow);
        }
        for(auto r = 1; r < rMax; ++r)
        {
            if(pFlow.count({r,0})) // visited
                continue;
            
            _dfs(r,0, heights, pFlow);
        }

        // Atlantic Flow
        for(auto r = 0; r < rMax; ++r)
        {

            if(aFlow.count({r,cMax-1})) // visited
                continue;
            
            _dfs(r,cMax-1, heights, aFlow);
        }
        for(int c = cMax-2; c >= 0; --c)
        {
            if(aFlow.count({rMax-1,c})) // visited
                continue;
            
            _dfs(rMax-1,c, heights, aFlow);
        }
        // Intersection of Pacific and Atlantic
        vector<vector<int>> out;
        for(auto &e : pFlow)
            if(aFlow.count(e))
                out.push_back({e.first, e.second});
        return out;
    }
};
