struct SegNode{
    int L;
    int R;
    int sum;
    SegNode* left;
    SegNode* right;
    SegNode(int LLimit, int RLimit, int total = 0):L(LLimit), R(RLimit), sum(total), left(nullptr), right(nullptr){};
};

class SegmentTree {
public:
    SegNode* constructTree(int L, int R, vector<int>& nums)
    {
        SegNode *node = new SegNode(L, R); 
        if(L == R)
            node->sum = nums[L];
        else
        {
            int M = (L + R) / 2; 
            node->left = constructTree(L, M, nums);
            node->right = constructTree(M+1, R, nums);
            node->sum = node->left->sum + node->right->sum;
        }
        return node;
    }

    SegmentTree(vector<int>& nums) {
       
        root = constructTree(0, nums.size()-1, nums);
    }
    void updateNode(SegNode* node, int index, int val)
    {
        if(node->L == node->R)
        {
            node->sum = val;
            return;
        }

        int M = (node->L + node->R) / 2;
        if(index > M)
            updateNode(node->right, index, val);
        else
            updateNode(node->left, index, val);

        node->sum = node->left->sum + node->right->sum;
    }
    void update(int index, int val) {
        if(index < 0 || index > root->R)
            return;

        // O(log N)
        updateNode(root, index, val);
    }
    
    int queryNode(SegNode* n, int L, int R)
    {
        if(n->L == L && n->R == R)
            return n->sum;

        int M = (n->L + n->R) / 2;
        if (L > M)
            return queryNode(n->right, L, R);
        else if(R <= M)
            return queryNode(n->left, L, R);
        
        return queryNode(n->left, L, M) + queryNode(n->right, M+1, R);

    }
    int query(int L, int R) {
        return queryNode(root, L, R);
    }
    SegNode* root;
};
