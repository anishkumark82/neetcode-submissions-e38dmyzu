/*
// Definition for a Node.
class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() {
        val = 0;
        neighbors = vector<Node*>();
    }
    Node(int _val) {
        val = _val;
        neighbors = vector<Node*>();
    }
    Node(int _val, vector<Node*> _neighbors) {
        val = _val;
        neighbors = _neighbors;
    }
};
*/
Node* _dfs(Node *node, unordered_map<Node*, Node*> &nodeMap)
{
    if(node == nullptr)
        return nullptr;

    if(nodeMap.count(node))
        return nodeMap[node];
    
    nodeMap[node] = new Node(node->val);

    for(auto &n : node->neighbors)
        nodeMap[node]->neighbors.push_back(_dfs(n, nodeMap));

    return nodeMap[node];
}

class Solution {
public:
    Node* cloneGraph(Node* node) {

        unordered_map<Node*, Node*> nodeMap;
        return _dfs(node, nodeMap);
    }
};
