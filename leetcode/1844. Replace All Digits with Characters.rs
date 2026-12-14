impl Solution {
    pub fn replace_digits(s: String) -> String {
        let n = s.len();
        let mut characters = s.chars().collect::<Vec<_>>();

        for i in (1..n).step_by(2) {
            let letter = characters[i - 1] as u8;
            let digit = characters[i] as u8 - 48;
            characters[i] = (letter + digit) as char;
        }

        characters.iter().collect::<String>()
    }
}