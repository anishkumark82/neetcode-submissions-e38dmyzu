class Solution {
    // [2  3  1  5   4] k = 2
private:
    int partitionSort(vector<int>& nums, int start, int end)
    {
        int pivot = nums[end];
        int j = start;
        for(auto i = start; i < end; ++i)
        {
            if(nums[i] < pivot)
            {
                swap(nums[i], nums[j]);
                j++;
            }
        }
        swap(nums[j], nums[end]);
        return j;
    }
public:
    int findKthLargest(vector<int>& nums, int k) {
        int nK = nums.size()-k;
        int l = 0;
        int p = -1;
        int h = nums.size()-1;
        do
        {
            p = partitionSort(nums, l, h);
            if(p < nK)
                l = p+1;
            else  
                h = p-1;
                
        }while(p != nK);
        return nums[p];
    }
};
