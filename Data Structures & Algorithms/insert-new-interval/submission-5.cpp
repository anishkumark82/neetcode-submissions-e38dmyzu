class Solution {
public:
    vector<vector<int>> insert(vector<vector<int>>& intervals, vector<int>& newInterval) {
        vector<vector<int>> out;
        // edge cases
        if(intervals.size() == 0)
            return {newInterval};

        if(newInterval[1] < intervals[0][0])
        {
            out.push_back(newInterval);
            out.insert(out.end(), intervals.begin(), intervals.end());
            return out;
        }
        if(newInterval[0] > intervals.back()[1])
        {
            out.insert(out.end(), intervals.begin(), intervals.end());
            out.push_back(newInterval);
            return out;
        }
        bool newIntervalAdded = false;
        for(auto i = 0; i < intervals.size();)
        {
            if(!newIntervalAdded)
            {
                if(intervals[i][0] >= newInterval[0])
                {
                    out.push_back(newInterval);
                    newIntervalAdded = true;
                }
                else if(intervals[i][1] >= newInterval[0]) // overlap detected
                {
                    out.push_back({intervals[i][0], max(newInterval[1], intervals[i][1])});
                    newIntervalAdded = true;
                    i++;
                }
                else
                {
                    out.push_back(intervals[i]);
                    i++;
                }
            }
            else
            {
                if(out.back()[1] >= intervals[i][0])
                    out.back()[1] = max(intervals[i][1], out.back()[1]);
                else
                    out.push_back(intervals[i]);
                i++;
            }
            
        }
        return out;
    }
};
