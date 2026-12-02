class Solution {
private: 
    bool _dfs(int src, vector<vector<int>> &adj, unordered_set<int> &visited, unordered_set<int> &path)
    {
        if(path.count(src))
            return false;
        
        if(visited.count(src))
            return true;
        
        visited.insert(src);
        path.insert(src);

        for(auto &v : adj[src])
            if(!_dfs(v, adj, visited, path))
                return false;
        path.erase(src);
        return true;
    }
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        // Adj List
        vector<vector<int>> adj(numCourses);
        for(auto &p : prerequisites)
            adj[p[0]].push_back(p[1]);
        
        unordered_set<int> visited;
        unordered_set<int> path;
        for(auto i = 0; i < numCourses; ++i)
            if(!_dfs(i, adj, visited, path))
                return false;
        
        return true;
    }
};
