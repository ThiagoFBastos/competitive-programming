impl Solution {
    pub fn sort_vowels(s: String) -> String {
        let characters = s.chars().collect::<Vec<_>>();
        let vowels = ['a', 'A', 'e', 'E', 'i', 'I', 'o', 'O', 'u', 'U'];
        let n = s.len();
        let mut answer = String::with_capacity(n);
        let mut sorted_vowels = Vec::new();

        for &ch in &characters {
            if vowels.contains(&ch) {
                sorted_vowels.push(ch);
            }
        }

        sorted_vowels.sort();
        sorted_vowels.reverse();

        for ch in characters {
            if vowels.contains(&ch) {
                let last = sorted_vowels.pop().unwrap();
                answer.push(last);
            } else {
                answer.push(ch);
            }
        }

        answer
    }
}