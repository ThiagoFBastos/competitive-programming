impl Solution {
    pub fn stone_game_ii(piles: Vec<i32>) -> i32 {
        let INF: i32 = 1_000_000_000;
        let n = piles.len();
        let mut dp = vec![vec![None; n + 1]; n + 1];
        let mut prefix = vec![0; n + 1];

        for (i, &val) in piles.iter().enumerate() {
            prefix[i + 1] = prefix[i] + val;
        }

        for i in 1..=n {
            dp[n][i] = Some(0);
        }

        let answer = Self::stone_game(&prefix, &mut dp, 0, 1) + prefix[n];

        answer / 2
    }

    fn stone_game(prefix: &[i32], dp: &mut [Vec<Option<i32>>], i: usize, m: usize) -> i32 {
        if let Some(answer) = dp[i][m] {
            return answer;
        }

        let mut answer = i32::MIN;
        let n = (prefix.len() - i - 1).min(2 * m);

        for step in 1..=n {
            let diff = prefix[i + step] - prefix[i] - Self::stone_game(prefix, dp, i + step, step.max(m));
            answer = answer.max(diff);
        }

        dp[i][m] = Some(answer);

        answer
    }
}