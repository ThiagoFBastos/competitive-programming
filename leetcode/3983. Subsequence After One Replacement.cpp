class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        const int n = static_cast<int>(t.size());
        const int m = static_cast<int>(s.size());
        constexpr int INF = 1e9;
        vector<int> prefix(n, 0), suffix(n + 1, -INF);

        if(m == 1)
            return true;
            
        for(int i = 0, j = 0; i < n; ++i) {
            if(j < m && t[i] == s[j]) ++j;
            prefix[i] = j;
        }

        for(int i = n - 1, j = m - 1; i >= 0; --i) {
            if(j >= 0 && t[i] == s[j]) --j;
            suffix[i] = m - j - 1;
        }

        if(prefix.back() == m)
            return true;

        for(int i = 0; i < n; ++i) {

            if((i > 0 && prefix[i - 1] + suffix[i + 1] >= m - 1) || suffix[i + 1] >= m - 1 || (i > 0 && prefix[i - 1] >= m - 1))
                return true;
        }

        return false;
    }
};