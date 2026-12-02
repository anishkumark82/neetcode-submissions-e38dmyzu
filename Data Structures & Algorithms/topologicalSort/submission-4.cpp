class Solution {
private:
    bool _dfs(int src, vector<vector<int>> &adj, unordered_set<int> &visited, unordered_set<int> & path, vector<int> &top)
    {
        if(path.count(src))
            return false;
        
        if(visited.count(src))
            return true;
        
        visited.insert(src);
        path.insert(src);

        for(auto &v : adj[src])
            if(!_dfs(v, adj, visited, path, top))
                return false;
        
        path.erase(src);
        top.push_back(src);

        return true;
    }
public:
    vector<int> topologicalSort(int n, vector<vector<int>>& edges) {
        vector<vector<int>> adj(n);
        for(auto &e : edges)
            adj[e[0]].push_back(e[1]);

        // Book keeping
        unordered_set<int> visited;
        unordered_set<int> path;
        vector<int> top;
        for(auto i = 0; i < n; ++i)
            if(!_dfs(i, adj, visited, path, top))
                return {};

        reverse(top.begin(), top.end());
        return top;
    }

};
