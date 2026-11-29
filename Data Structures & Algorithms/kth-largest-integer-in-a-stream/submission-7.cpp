class KthLargest {
public:
    KthLargest(int k, vector<int>& nums):mK(k) {

        for(auto &n : nums)
        {
            minHeap.push(n);
            if(minHeap.size() > k)
                minHeap.pop();
        }
    }
    
    int add(int val) {
        minHeap.push(val);
        if(minHeap.size() > mK)
            minHeap.pop();
        return minHeap.top();
    }
    int mK;
    priority_queue<int, vector<int>, greater<int>> minHeap;
};
