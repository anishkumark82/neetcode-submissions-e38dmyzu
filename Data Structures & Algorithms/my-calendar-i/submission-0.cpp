struct SegNode{
    int start;
    int end;
    SegNode *left;
    SegNode *right;
    SegNode(int s, int e):start(s), end(e), left(nullptr), right(nullptr){}
};
class MyCalendar {
public:
    MyCalendar():root(nullptr) {
    }
    SegNode* insert(SegNode* n, int s, int e, bool &success)
    {
        if(n == nullptr)
        {
            success = true;
            return new SegNode(s, e);
        }
        
        if(s >= n->end)
            n->right = insert(n->right, s, e, success);
        else if(e <= n->start)
            n->left = insert(n->left, s, e, success);
        return n;
    }

    bool book(int startTime, int endTime) {
        bool success = false;
        root = insert(root, startTime, endTime, success);
        return success;
    }
private:
    SegNode *root;
};

/**
 * Your MyCalendar object will be instantiated and called as such:
 * MyCalendar* obj = new MyCalendar();
 * bool param_1 = obj->book(startTime,endTime);
 */