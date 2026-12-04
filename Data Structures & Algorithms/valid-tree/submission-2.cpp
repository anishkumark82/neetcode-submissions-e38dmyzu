class UnionFind{
public:
    UnionFind(int n)
    {
        rank.resize(n, 1);
        parent.resize(n);
        for(auto i = 0; i < parent.size(); ++i)
            parent[i] = i;
        numComp = n;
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

    bool _Union(int x, int y)
    {
        int pX = find(x);
        int pY = find(y);

        if(pX == pY) // cycle detected
            return false;
        
        if(rank[pX] >= rank[pY])
        {
            rank[pX] += rank[pY];
            parent[pY] = pX;
        }
        else
        {
            rank[pY] += rank[pX];
            parent[pX] = pY;
        }
        numComp--;
        return true;
    }

    bool isConnected()
    {
        return (numComp == 1);
    }
private:
    vector<int>rank;
    vector<int>parent;
    int numComp;
};
class Solution {
public:
    bool validTree(int n, vector<vector<int>>& edges) {
        // Fully connected and should not have a cycle
        UnionFind uf(n);
        for(auto &e : edges)
        {
            if(!uf._Union(e[0], e[1]))
                return false;
        }
        return (uf.isConnected());
    }

};
