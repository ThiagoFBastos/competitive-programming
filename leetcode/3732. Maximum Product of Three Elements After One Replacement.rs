impl Solution {
    pub fn max_product(mut nums: Vec<i32>) -> i64 {
        let mut borders = Vec::new();
        let n = nums.len();

        nums.sort();

        if n <= 4 {
            for &val in &nums {
                borders.push(val as i64);
            }
        } else {
            borders.push(nums[0] as i64);
            borders.push(nums[1] as i64);
            borders.push(nums[n - 2] as i64);
            borders.push(nums[n - 1] as i64);
        }

        const N: i64 = 100_000;
        let mut answer = i64::MIN;

        for val in [-N, N] {
            for i in 0..borders.len() {
                for j in i+1..borders.len() {
                    answer = answer.max(val * borders[i] * borders[j]);
                }
            }
        }

        answer
    }
}