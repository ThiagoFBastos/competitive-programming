impl Solution {
    pub fn max_sum(grid: Vec<Vec<i32>>) -> i32 {
        let n = grid.len();
        let m = grid[0].len();
        let cells = [[1, 1, 1], [0, 1, 0], [1, 1, 1]];
        let mut answer = 0;

        for i in 0..=n - 3 {
            for j in 0..=m - 3 {
                let mut sum = 0;

                for x in 0..3 {
                    for y in 0..3 {
                        sum += cells[x][y] * grid[i + x][j + y];
                    }
                }

                answer = answer.max(sum);
            }
        }

        answer
    }
}