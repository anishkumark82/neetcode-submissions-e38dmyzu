class UnionFind{
public:
    UnionFind(int n)
    {
        numComp = n;
        rank.resize(n, 1);
        parent.resize(n);
        for(auto i = 0; i < n; ++i)
            parent[i] = i;
    }

    int find(int x)
    {
        int result = parent[x];
        if(result != x) // path compression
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

        if(pX == pY) // detected loop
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
    int getNumComponents()
    {
        return numComp;
    }
private:
    vector<int> rank;
    vector<int> parent;
    int numComp;
};
class Solution {

public:
    int countComponents(int n, vector<vector<int>>& edges) {
        UnionFind uf(n);
        for(auto &e : edges)
            uf._union(e[0], e[1]);
        return uf.getNumComponents();
    }
};
