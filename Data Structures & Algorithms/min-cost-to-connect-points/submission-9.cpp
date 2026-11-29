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

        if(pX == pY) // found a cycle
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
    int getComponents()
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
    int minCostConnectPoints(vector<vector<int>>& points) {
        priority_queue<tuple<int,int,int>, vector<tuple<int,int,int>>, greater<tuple<int,int,int>>> minHeap;
        for(auto i = 0; i < points.size(); ++i)
            for(auto j = i+1; j < points.size(); ++j)
            {
                int dist = abs(points[i][0] - points[j][0]) + abs(points[i][1] - points[j][1]);
                minHeap.push({dist, i, j});
            }
        // Using Kruskal's algorithm
        UnionFind uf(points.size());
        int minCost = 0;

        while(!minHeap.empty() && uf.getComponents() != 0)
        {
            auto [wt, u, v] = minHeap.top();
            minHeap.pop();

            if(!uf._union(u,v)) // cycle detected
                continue;

            minCost += wt;
        }
        return minCost;
    }
};
