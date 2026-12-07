class Solution {
public:
    int subarraysWithKDistinct(vector<int>& nums, int k) {
        int lo {}, hi {};
        const int n = static_cast<int>(nums.size());
        vector<int> freq_lo(n + 1, 0), freq_hi(n + 1, 0);
        int cnt_lo {}, cnt_hi {}, ans {};

        for(int i = 0; i < n; ++i) {
            if(freq_lo[nums[i]]++ == 0)
                ++cnt_lo;

            if(freq_hi[nums[i]]++ == 0)
                ++cnt_hi;

            while(lo <= i && cnt_lo >= k) {
                if(--freq_lo[nums[lo]] == 0)
                    --cnt_lo;
                ++lo;
            }

            while(hi < lo && cnt_hi > k) {
                if(--freq_hi[nums[hi]] == 0)
                    --cnt_hi;
                ++hi;
            }

            if(cnt_hi == k)
                ans += lo - hi;
        }

        return ans;
    }
};