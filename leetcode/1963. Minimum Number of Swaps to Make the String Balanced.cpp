class Solution {
public:
    int minSwaps(string s) {
        const int n = static_cast<int>(s.size());
        int answer {}, sum {}, hi = n - 1;

        for(int i = 0; i < n; ++i) {
            const char ch = s[i];

            if(ch == '[')
                ++sum;
            else
                --sum;

            if(sum < 0) {
                while(hi > i && s[hi] == ']')
                    --hi;

                ++answer;
                s[hi] = ']';
                sum += 2;
            }
        }

        return answer;
    }
};