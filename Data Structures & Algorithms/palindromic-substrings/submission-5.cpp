class Solution {
public:
    int countSubstrings(string s) {
        int cnt = 0;

        for(auto i = 0; i < s.length(); ++i)
        {
            // Determine number of odd palindromes with the current element as center
            int L = i-1;
            int R = i+1;
            cnt++;
            while(L >= 0 && R < s.length() && s[L] == s[R])
            {
                L--;
                R++;
                cnt++;
            }

            // Determine number of even palindromes with current and adjacent element
            L = i;
            R = i+1;
            while(L >= 0 && R < s.length() && s[L] == s[R])
            {
                L--;
                R++;
                cnt++;
            }
        }
        return cnt;
    }
};
