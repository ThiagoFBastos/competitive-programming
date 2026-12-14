impl Solution {
    pub fn triangular_sum(nums: Vec<i32>) -> i32 {
        const MOD: i32 = 10;
        let n = nums.len();
        let mut c = vec![vec![0; n]; 2];

        c[0][0] = 1;

        for i in 1..n {
            c[1][0] = 1;
            c[1][i] = 1;

            for j in 1..i {
                c[1][j] = c[0][j] + c[0][j - 1];

                if c[1][j] >= MOD {
                    c[1][j] -= MOD;
                }
            }

            for j in 0..=i {
                c[0][j] = c[1][j];
            }
        }

        let mut answer = 0;

        for i in 0..n {
            answer = (answer + nums[i] * c[0][i]) % MOD;
        }

        answer
    }
}