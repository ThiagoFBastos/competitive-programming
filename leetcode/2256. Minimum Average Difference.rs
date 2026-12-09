impl Solution {
    pub fn minimum_average_difference(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        let mut prefix = vec![0; n + 1];

        for i in 1..=n {
            prefix[i] = nums[i - 1] as i64 + prefix[i - 1];
        }

        let mut answer = (i64::MAX, usize::MAX);

        for i in 1..=n {
            let left = prefix[i] / i as i64;
            let right = if i < n { (prefix[n] - prefix[i]) / (n - i) as i64 } else { 0 };
            let diff = (left - right).abs();

            answer = answer.min((diff, i - 1));
        }

        answer.1 as i32
    }
}