class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        return countDownPyramids(grid) + countDownPyramids(upSideDown(grid));
    }

private:
    vector<vector<int>> upSideDown(const vector<vector<int>>& grid) {
        const size_t n = grid.size();
        const size_t m = grid[0].size();
        vector<vector<int>> result(n, vector<int>(m));

        for(int i = 0; i < n; ++i)
            for(int j = 0; j < m; ++j)
                result[i][j] = grid[n - i - 1][j];

        return result;
    }

    int countDownPyramids(const vector<vector<int>>& grid) {
        const int n = static_cast<int>(grid.size());
        const int m = static_cast<int>(grid[0].size());
        map<int, int> frequency;
        vector<vector<int>> suffix(n, vector<int>(m + 1, 0));
        int answer {};

        for(int i = 0; i < n; ++i) {
            for(int j = m - 1; j >= 0; --j) {
                suffix[i][j] = 1 + suffix[i][j + 1];

                if(grid[i][j] == 0)
                    suffix[i][j] = 0;
            }
        }

        for(int j = 0; j < m; ++j) {
            int low = min(n - 1, j);

            frequency.clear();

            for(int i = low; i >= 0; --i) {
                const int cnt = suffix[i][j - i] - 2 * i + 1;

                ++frequency[cnt];

                while(!frequency.empty() && low > i && frequency.begin()->first + 2 * (i - 1) < 0) {
                    const int cnt = suffix[low][j - low] - 2 * low + 1;

                    if(--frequency[cnt] == 0)
                        frequency.erase(cnt);

                    --low;
                }

                answer += low - i;
            }
        }

        for(int i = 1; i < n; ++i) {
            int low = min(n - 1, i + m - 1);

            frequency.clear();
            
            for(int k = low; k >= i; --k) {
                const int cnt = suffix[k][m - 1 - k + i] - 2 * k + 1;
                
                ++frequency[cnt];

                while(!frequency.empty() && low > k && frequency.begin()->first + 2 * (k - 1) < 0) {
                    const int cnt = suffix[low][m - 1 - low + i] - 2 * low + 1;

                    if(--frequency[cnt] == 0)
                        frequency.erase(cnt);

                    --low;
                }

                answer += low - k;
            }
        }

        return answer;
    }
};