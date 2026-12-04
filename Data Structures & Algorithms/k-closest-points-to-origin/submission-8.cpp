class Solution {
private:
    int partition(vector<pair<int,int>> &dist, int start, int end)
    {
        int pivot = dist[end].first;
        int j = start;
        for(auto i = start;i < end; ++i)
        {
            if(dist[i].first < pivot)
            {
                swap(dist[i], dist[j]);
                j++;
            }
        }
        swap(dist[j], dist[end]);
        return j;
    }

public:
    vector<vector<int>> kClosest(vector<vector<int>>& points, int k) {
        // <dist, idx>
        vector<pair<int,int>> dist;
        for(auto i = 0; i < points.size(); ++i) // O(n)
        {
            int d = points[i][0] * points[i][0] + points[i][1] * points[i][1];
            dist.push_back({d, i});
        }

        // Partition array at k
        int p = -1;
        int l = 0;
        int h = points.size()-1;
        do{
            p = partition(dist, l, h);
            if(p < k-1)
                l = p+1;
            else if(p > k-1)
                h = p-1;
        }while(p != k-1);

        vector<vector<int>> out;
        for(auto i = 0; i < k; ++i)
            out.push_back(points[dist[i].second]);
        return out;
    }
};
