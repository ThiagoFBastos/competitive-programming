impl Solution {
    pub fn minimum_distance(points: Vec<Vec<i32>>) -> i32 {
        const INF: i32 = 1_000_000_000;
        let n = points.len();
        let mut left = [-INF; 4];
        let mut right = vec![[-INF; 4]; n + 1];
        let delta = [(-1, -1), (-1, 1), (1, -1), (1, 1)];

        for i in (0..n).rev() {
            assert_eq!(points[i].len(), 2);

            let x = points[i][0];
            let y = points[i][1];

            for j in 0..4 {
                right[i][j] = right[i + 1][j];
            }

            for j in 0..4 {
                let (dx, dy) = delta[j];
                let sum = x * dx + y * dy;
                right[i][j] = right[i][j].max(sum);
            }
        }

        let mut min_max_dist = INF;

        for i in 0..n {
            let x = points[i][0];
            let y = points[i][1];

            let mut max_dist = -INF;

            for j in 0..4 {
                let sum = left[j].max(right[i + 1][j]) + right[i + 1][!j & 3].max(left[!j & 3]);
                max_dist = max_dist.max(sum);
            }

            min_max_dist = min_max_dist.min(max_dist);

            for j in 0..4 {
                let (dx, dy) = delta[j];
                let sum = x * dx + y * dy;
                left[j] = left[j].max(sum);
            }
        }

        min_max_dist
    }
}