class Solution {
private:
    bool _dfs(int r, int c, vector<vector<char>>& board, string& word, int i)
    {
        if(i == word.size())
            return true;

        bool rInBounds = r >= 0 && r < board.size();
        bool cInBounds = c >= 0 && c < board[0].size();

        if(!rInBounds || !cInBounds)
            return false;
        
        if(board[r][c] != word[i])
            return false;
        
        // board[r][c] = word[i]
        char tmp = board[r][c];
        board[r][c] = '*';

        bool ret = false;
        for(auto &N : NBRS)
        {
            if(_dfs(r + N[0], c + N[1], board, word, i+1))
            {
                ret = true; // found a match
                break;
            }
        }

        board[r][c] = tmp;
        return ret;
    }
    const vector<vector<int>> NBRS{{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
public:
    bool exist(vector<vector<char>>& board, string word) {
        
        for(auto r = 0; r < board.size(); ++r)
            for(auto c = 0; c < board[0].size(); ++c)
                if(_dfs(r, c, board, word, 0))
                    return true;
        return false;
    }
};
