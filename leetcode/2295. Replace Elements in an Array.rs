use std::collections::HashMap;

impl Solution {
    pub fn array_change(mut nums: Vec<i32>, operations: Vec<Vec<i32>>) -> Vec<i32> {
        let mut indices = HashMap::new();

        for (i, &val) in nums.iter().enumerate() {
            indices.insert(val, i);
        }

        for op in operations {
            assert_eq!(op.len(), 2);
            let from = op[0];
            let to = op[1];

            let idx = *indices.get(&from).unwrap();

            indices.remove(&from);
            indices.insert(to, idx);
            nums[idx] = to;
        }

        nums
    }
}