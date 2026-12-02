use std::collections::VecDeque;

impl Solution {
    pub fn smallest_string_with_swaps(s: String, pairs: Vec<Vec<i32>>) -> String {
        let n = s.len();
        let mut vis = vec![false; n];
        let mut queue = VecDeque::with_capacity(n);
        let mut graph = vec![vec![]; n];
        let mut characters = s.chars().collect::<Vec<_>>();

        for edge in pairs {
            assert_eq!(edge.len(), 2);

            let u = edge[0] as usize;
            let v = edge[1] as usize;

            graph[u].push(v);
            graph[v].push(u);
        }

        for u in 0..n {
            if vis[u] {
                continue;
            }

            let mut indices = Vec::new();

            queue.clear();
            queue.push_back(u);
            vis[u] = true;

            while let Some(u) = queue.pop_front() {

                indices.push(u);

                for &v in &graph[u] {
                    if vis[v] {
                        continue;
                    }

                    vis[v] = true;
                    queue.push_back(v);
                }
            }

            let mut values = indices.iter().map(|&idx| characters[idx]).collect::<Vec<_>>();
            let m = indices.len();

            indices.sort();
            values.sort();

            for i in 0..m {
                characters[indices[i]] = values[i];
            }
        }

        let answer = characters.iter().collect::<String>();

        answer
    }
}