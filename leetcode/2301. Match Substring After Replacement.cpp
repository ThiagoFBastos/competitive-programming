class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        const int n = static_cast<int>(s.size());
        const int m = static_cast<int>(sub.size());
        constexpr int ASCII = 128;
        bool mapping[ASCII][ASCII] = {{false}};

        for(const auto& mp : mappings) {
            assert(mp.size() == 2);
            const char from = (int)mp[0], to = (int)mp[1];
            mapping[from][to] = true;
        }

        bool ok {};

        for(int i = 0; i <= n - m && !ok; ++i) {
            bool can = true;
            for(int j = 0; j < m && can; ++j)
                can = can && (s[i + j] == sub[j] || mapping[sub[j]][s[i + j]]);
            ok = ok || can;
        }

        return ok;
    }
};