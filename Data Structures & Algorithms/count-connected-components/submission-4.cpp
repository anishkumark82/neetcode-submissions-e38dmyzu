

class Solution {
private:
    void _dfs(int src, vector<vector<int>> &adj, unordered_set<int> &visited)
    {
        if(visited.count(src))
            return;

        visited.insert(src);

        for(auto &v : adj[src])
            _dfs(v, adj, visited);
    }
public:
    int countComponents(int n, vector<vector<int>>& edges) {
        vector<vector<int>> adj(n);

        for(auto &e : edges)
        {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }

        unordered_set<int> visited;
        int numComp = 0;
        for(auto i = 0; i < n; ++i)
            if(!visited.count(i))
            {
                _dfs(i, adj, visited);
                numComp++;
            }
        return numComp;
    }
};
