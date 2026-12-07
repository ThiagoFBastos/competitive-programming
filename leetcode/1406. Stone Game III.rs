impl Solution {
    pub fn stone_game_iii(stone_value: Vec<i32>) -> String {
        const INF: i32 = 1_000_000_000;
        let n = stone_value.len();
        let mut dp = vec![[-INF; 2]; n + 1];

        dp[n][0] = 0;
        dp[n][1] = 0;
        
        for i in (0..n).rev() {
            let m = 3.min(n - i);

            for j in 0..2 {
                let mut sum = 0;

                for k in 0..m {
                    sum += stone_value[i + k];
                    dp[i][j] = dp[i][j].max(sum - dp[i + k + 1][j ^ 1]);
                }
            }
        }

        let winner = if dp[0][0] > 0 {
            "Alice".to_string()
        } else if dp[0][0] < 0 {
            "Bob".to_string()
        } else {
            "Tie".to_string()
        };

        winner
    }
}