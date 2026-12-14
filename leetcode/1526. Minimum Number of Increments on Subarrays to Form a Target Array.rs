use std::collections::VecDeque;
use std::cmp::Reverse;

pub trait FenwickTreeConstants {
    fn initial() -> Self; // the initial constant
}

impl FenwickTreeConstants for i32 {
    fn initial() -> Self {
        0
    }
}

#[derive(Clone)]
pub struct FenwickTree<T, OP> {
    data: Vec<T>,      // the fenwick tree data
    pub length: usize, // the number of elements of the fenwick tree
    op: OP,            // the binary operator to apply an operation in the fenwick tree
}

impl<T: FenwickTreeConstants + Copy, OP: Fn(T, T) -> T> FenwickTree<T, OP> {
    /**
     * create a new instance of FenwickTree
     * @param length the number of elements of the Fenwick Tree
     * @param op the binary function that handles with operations
     * @return the new instance of FenwickTree
     */
    pub fn new(length: usize, op: OP) -> Self {
        Self {
            data: vec![T::initial(); length + 1],
            length,
            op,
        }
    }

    /**
     * find the result of an operation of first k elements
     * @param k the number of the first elements for which we want to find the result
     */
    pub fn query(&self, mut k: usize) -> T {
        let mut result = T::initial();

        assert!(k <= self.length);

        while k > 0 {
            result = (self.op)(result, self.data[k]);
            k -= k & (!k + 1);
        }

        result
    }

    /**
     * update a value to the element at position k
     * @param k the position for which we want to modify
     * @param value the value for which we want to apply
     */
    pub fn update(&mut self, mut k: usize, value: T) {
        assert!(k > 0);

        while k <= self.length {
            self.data[k] = (self.op)(self.data[k], value);
            k += k & (!k + 1);
        }
    }
}

impl Solution {
    pub fn min_number_operations(target: Vec<i32>) -> i32 {
        let n = target.len();
        let mut low = vec![0; n];
        let mut high = vec![0; n];
        let mut min_queue: VecDeque<(i32, usize)> = VecDeque::with_capacity(n);

        for (i, &val) in target.iter().enumerate() {
            while !min_queue.is_empty() && min_queue.back().unwrap().0 >= val {
                min_queue.pop_back();
            }

            low[i] = if min_queue.is_empty() {
                0
            } else {
                min_queue.back().unwrap().1 + 1
            };

            min_queue.push_back((val, i));
        }

        min_queue.clear();

        for (i, &val) in target.iter().enumerate().rev() {
            while !min_queue.is_empty() && min_queue.back().unwrap().0 >= val {
                min_queue.pop_back();
            }

            high[i] = if min_queue.is_empty() {
                n - 1
            } else {
                min_queue.back().unwrap().1 - 1
            };

            min_queue.push_back((val, i));
        }

        let mut intervals = Vec::with_capacity(n);

        for i in 0..n {
            intervals.push((low[i], high[i], target[i], i));
        }

        Self::min_number_incrementts(intervals)
    }

    fn min_number_incrementts(mut intervals: Vec<(usize, usize, i32, usize)>) -> i32 {
        let n = intervals.len();
        let mut answer = 0;

        let mut ft = FenwickTree::new(n, |x: i32, y: i32| x + y);

        intervals.sort_by_key(|&(l, r, _, _)| (l, Reverse(r)));

        for (l, r, x, idx) in intervals {
            let cnt = x - ft.query(idx + 1);
            answer += cnt;
            ft.update(l + 1, cnt);
            ft.update(r + 2, -cnt);  
        }

        answer
    }
}