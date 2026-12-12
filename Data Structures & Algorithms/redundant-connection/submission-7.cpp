class UnionFind{
public:
    UnionFind(int n)
    {
        rank.resize(n+1, 1);
        parent.resize(n+1);
        for(auto i = 0; i < n+1; ++i)
            parent[i] = i;
        numComp = n+1;
    }
    int find(int x)
    {
        int result = parent[x];
        if(result != x)
        {
            result = find(parent[x]);
            parent[x] = result;
        }
        return result;
    }
    bool _union(int x, int y)
    {
        int pX = find(x);
        int pY = find(y);
        if(pX == pY) // cycle
            return false;
        if(rank[pX] >= rank[pY])
        {
            parent[pY] = pX;
            rank[pX] += rank[pY];
        }
        else
        {
            parent[pX] = pY;
            rank[pY] += rank[pX];
        }
        numComp--;
        return true;
    }

private:
    vector<int> rank;
    vector<int> parent;
    int numComp;
};
class Solution {
public:
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        UnionFind uf(edges.size());
        for(auto &e : edges)
            if(!uf._union(e[0], e[1]))
                return {e};
        throw;
    }
};
