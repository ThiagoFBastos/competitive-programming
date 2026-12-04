struct Trie {
    pointer: Vec<[Option<usize>; 2]>,
    count: Vec<[usize; 2]>,
    nodes: usize
}

impl Trie {

    fn new() -> Self {

        Self {
            pointer: vec![[None, None]],
            count: vec![[0, 0]],
            nodes: 1
        }
    }

    fn add(&mut self, num: i32) {
        let mut node = 0;

        for i in (0..20).rev() {
            let bit = ((num >> i) & 1) as usize;

            if self.pointer[node][bit].is_none() {
                let idx = self.nodes;
                self.pointer.push([None, None]);
                self.count.push([0, 0]);
                self.pointer[node][bit] = Some(idx);
                self.nodes += 1;
            }

            self.count[node][bit] += 1;
            node = self.pointer[node][bit].unwrap();
        }
    }

    fn remove(&mut self, num: i32) {
        let mut node = 0;
    
        for i in (0..20).rev() {
            let bit = ((num >> i) & 1) as usize;

            if self.pointer[node][bit].is_none() {
                break;
            }

            self.count[node][bit] -= 1;
            node = self.pointer[node][bit].unwrap();
        }
    }

    fn max_xor(&self, num: i32) -> i32 {
        let mut node = 0;
        let mut answer = 0;

        for i in (0..20).rev() {
            let bit = ((num >> i) & 1) as usize;

            if self.count[node][bit ^ 1] > 0 {
                answer |= 1 << i;
                node = self.pointer[node][bit ^ 1].unwrap();
            } else {
                node = self.pointer[node][bit].unwrap();
            }
        }

        answer
    }
}

impl Solution {
    pub fn maximum_strong_pair_xor(mut nums: Vec<i32>) -> i32 {
        let n = nums.len();
        let mut lo = 0;
        let mut answer = 0;

        nums.sort();

        let mut trie = Trie::new();
        trie.add(nums[0]);

        for i in 1..n {

            while lo < i && nums[i] - nums[lo] > nums[lo] {
                trie.remove(nums[lo]);
                lo += 1;
            }

            trie.add(nums[i]);

            let xor = trie.max_xor(nums[i]);

            answer = answer.max(xor);
        }

        answer
    }
}