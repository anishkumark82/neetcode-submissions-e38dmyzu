class Solution {
private:
    bool _dfs(int src, vector<vector<int>> &adj, unordered_set<int> &visited, unordered_set<int> &path, vector<int> &p)
    {
        if(path.count(src))
            return false;

        if(visited.count(src))
            return true;

        visited.insert(src);
        path.insert(src);
        for(auto &v : adj[src])
            if(!_dfs(v, adj, visited, path, p))
                return false;
        path.erase(src);

        p.push_back(src);
        return true;
    }
public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        // Adj List
        vector<vector<int>> adj(numCourses);
        for(auto &p : prerequisites)
            adj[p[0]].push_back(p[1]);
        
        // book keeping
        unordered_set<int> visited;
        unordered_set<int> path;
        vector<int> preReq;

        // topological sort
        for(auto i = 0; i < numCourses; ++i)
            if(!_dfs(i, adj, visited, path, preReq))
                return {};
        
        return preReq;
    }
};
