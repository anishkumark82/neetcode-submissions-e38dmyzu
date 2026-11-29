class Solution {
public:
    int lastStoneWeight(vector<int>& stones) {
        priority_queue<int> maxHeap{stones.begin(), stones.end()};

        while(!maxHeap.empty() && maxHeap.size()!=1)
        {
            int t1 = maxHeap.top();
            maxHeap.pop();
            int t2 = maxHeap.top();
            maxHeap.pop();
            int diff = abs(t1-t2);
            if(diff)
                maxHeap.push(diff);
        }
        return maxHeap.empty() ? 0 : maxHeap.top();
    }
};
