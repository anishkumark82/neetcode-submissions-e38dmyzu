class Solution {
public:
    int carFleet(int target, vector<int>& position, vector<int>& speed) {
        vector<pair<int,double>> steps(position.size());
        for(auto i = 0; i < position.size(); ++i)
        {
            double s = static_cast<double>(target - position[i]) / speed[i];
            steps[i] = {position[i],s};
        }
        sort(steps.begin(), steps.end());
        // monotonic stack
        stack<double> mono;
        for(int i = position.size()-1; i >=0; --i)
        {
            if(mono.empty())
                mono.push(steps[i].second);
            else if(steps[i].second > mono.top())
                mono.push(steps[i].second);
        }
        return mono.size();
    }
};
