class Solution {
private:
    void _dfs(int r, int c, vector<vector<char>> &board)
    {
        bool rInBounds = r >= 0 && r < board.size();
        bool cInBounds = c >= 0 && c < board[0].size();
        if(!rInBounds || !cInBounds)
            return;
        
        if(board[r][c] != 'O')
            return;
        
        board[r][c] = 'T';
        for(auto &N : NBRS)
            _dfs(r+N[0], c+N[1], board);
    }
const vector<vector<int>> NBRS{{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
public:
    void solve(vector<vector<char>>& board) {
        // Reverse solution
        // Find O's which are not surrounded and replace with T
        int rMax = board.size();
        int cMax = board[0].size();
        for(auto r = 0; r < rMax; ++r)
        {
            if(board[r][0] == 'O')
                _dfs(r, 0, board);
            if(cMax != 0)
                if(board[r][cMax-1] == 'O')
                    _dfs(r, cMax-1, board);
        }

        for(auto c = 1; c < cMax-1; ++c)
        {
            if(board[0][c] == 'O')
                _dfs(0, c, board);
            if(rMax != 0)
                if(board[rMax-1][c] == 'O')
                    _dfs(rMax-1, c, board);
        }

        for(auto r = 0; r < rMax; ++r)
            for(auto c = 0; c < cMax; ++c)
            {
                if(board[r][c] == 'T')
                    board[r][c] = 'O';
                else if(board[r][c] == 'O')
                    board[r][c] = 'X';
            }
    }
};
