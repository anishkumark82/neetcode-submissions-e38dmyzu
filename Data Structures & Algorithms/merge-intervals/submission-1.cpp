class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        if(intervals.size() == 0)
            return {};
        vector<vector<int>> out;
        // Sorted intervals vector
        sort(intervals.begin(), intervals.end());
        out.push_back(intervals[0]);
        for(auto i = 1; i < intervals.size(); ++i)
        {
            if(out.back()[1] >= intervals[i][0])
                out.back()[1] = max(out.back()[1], intervals[i][1]);
            else
                out.push_back(intervals[i]);
        }
        return out;
    }
};
