class Solution {
public:
    int uniquePathsIII(vector<vector<int>>& grid) {
        optional<int> x0, y0;
        int free_space = 0;

        for(int i = 0; i < (int)grid.size(); ++i) {
            for(int j = 0; j < (int)grid[i].size(); ++j) {
                if(grid[i][j] == 1)
                    x0 = i, y0 = j;
                free_space += grid[i][j] != -1;
            }
        }

        assert(x0 && y0);

        marked[*x0][*y0] = 1;
        return backtracking(grid, *x0, *y0, free_space - 1);
    }
private:
    static constexpr int N = 20;
    array<bitset<N>, N> marked {};
    pair<int, int> delta[4] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

    int backtracking(const vector<vector<int>>& grid, int x, int y, int n) {
        if(grid[x][y] == 2 && n == 0)
            return 1;
        else if(n <= 0 || grid[x][y] == 2)
            return 0;

        int cnt {};

        for(const auto [dx, dy] : delta) {
            int i = x + dx, j = y + dy;

            if(i < 0 || i >= (int)grid.size() || j < 0 || j >= (int)grid[0].size() || grid[i][j] == -1 || marked[i][j])
                continue;

            marked[i][j] = 1;
            cnt += backtracking(grid, i, j, n - 1);
            marked[i][j] = 0;
        }

        return cnt;
    }
};