impl Solution {
    pub fn count_distinct_integers(mut nums: Vec<i32>) -> i32 {
        let n = nums.len();

        for i in 0..n {
            nums.push(Self::reverse(nums[i]));
        }

        nums.sort();
        nums.dedup();

        nums.len() as i32
    }

    fn reverse(mut n: i32) -> i32 {
        let mut answer = 0;

        while n > 0 {
            answer = 10 * answer + n % 10;
            n /= 10;
        }

        answer
    }
}