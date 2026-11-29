class UnionFind{
public:
    UnionFind(int n)
    {
        rank.resize(n, 1);
        parent.resize(n);
        for(auto i = 0; i < n; ++i)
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
    int minimumSpanningTree(vector<vector<int>>& edges, int n) {
        priority_queue<tuple<int,int,int>, vector<tuple<int,int,int>>, greater<tuple<int,int,int>>> minHeap;
        for(auto &e : edges)
            // <wt, u, v>
            minHeap.push({e[2], e[0], e[1]});
        UnionFind uf(n);
        int vEdgesCnt = 0;
        int minCost = 0;
        while(!minHeap.empty() && vEdgesCnt != n-1)
        {
            auto [wt, u, v] = minHeap.top();
            minHeap.pop();
            if(!uf._union(u,v)) // check for cycle
                continue;
            
            minCost += wt;
            vEdgesCnt++;
        }
        return (vEdgesCnt == n-1) ? minCost : -1;
    }
};
