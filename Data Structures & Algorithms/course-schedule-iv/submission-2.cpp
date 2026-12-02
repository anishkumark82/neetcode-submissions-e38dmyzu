class Solution {
private:
    void _dfs(int src, vector<vector<int>> &adj, unordered_set<int> &visited, vector<unordered_set<int>> &deps)
    {
        if(visited.count(src))
            return;

        visited.insert(src);

        for(auto &v : adj[src])
        {
            _dfs(v, adj, visited, deps);
            deps[src].insert(v);
            deps[src].insert(deps[v].begin(), deps[v].end());
        }
        return;
    }
public:
    vector<bool> checkIfPrerequisite(int numCourses, vector<vector<int>>& prerequisites, vector<vector<int>>& queries) {
        // Adj List
        vector<vector<int>> adj(numCourses);
        for(auto &p : prerequisites)
            adj[p[1]].push_back(p[0]);
        // pre-condition - no cycles
        vector<unordered_set<int>> deps(numCourses);
        unordered_set<int> visited;
        for(auto i = 0; i < numCourses;++i)
            _dfs(i, adj, visited, deps);

        // handle queries
        vector<bool> out;
        for(auto &q : queries)
            out.push_back(deps[q[1]].count(q[0]));
        return out;
    }
};