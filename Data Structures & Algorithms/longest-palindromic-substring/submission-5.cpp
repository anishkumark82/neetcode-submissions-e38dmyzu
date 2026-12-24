class Solution {
public:
    string longestPalindrome(string s) {
        // find the palindrome with the current element as middle element (for odd and even palindrome)
        int maxLen = 0;
        int mL = 0;
        int mR = 0;
        for(auto i = 0; i < s.length(); ++i)
        {
            // odd palindrome
            int L = i-1;
            int R = i+1;
            while(L >= 0 && R < s.length() && s[L] == s[R])
            {
                L--;
                R++;
            }
            // The final L and R 
            L = L+1;
            R = R-1;
            if(R-L + 1 > maxLen)
            {
                mL = L;
                mR = R;
                maxLen = R-L + 1;
            }

            L = i;
            R = i+1;
            while(L >= 0 && R < s.length() && s[L] == s[R])
            {
                L--;
                R++;
            }

            // The final L and R 
            L = L+1;
            R = R-1;
            if(R > L && R-L + 1 > maxLen)
            {
                mL = L;
                mR = R;
                maxLen = R-L + 1;
            }
        }
        return s.substr(mL, maxLen);
    }
};
