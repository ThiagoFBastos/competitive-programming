impl Solution {
    pub fn minimum_buckets(hamsters: String) -> i32 {
        let n = hamsters.len();
        let chars = hamsters.chars().collect::<Vec<_>>();
        let mut has_bucket = vec![false; n];

        for i in 0..n {
            if chars[i] == 'H' {
                if (i > 0 && has_bucket[i - 1]) || (i + 1 < n && has_bucket[i + 1]) {
                    continue;
                }

                if i + 1 < n && chars[i + 1] == '.' {
                    has_bucket[i + 1] = true;
                } else if i > 0 && chars[i - 1] == '.' {
                    has_bucket[i - 1] = true;
                } else {
                    return -1;
                }
            }
        }

        let answer = has_bucket.iter().filter(|&&x| x).count();

        answer as i32
    }
}