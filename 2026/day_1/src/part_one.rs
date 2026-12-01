use std::collections::HashMap;

use regex::Regex;

pub fn solve(input: String) {
    let parsed = parse(input);
    let mut counts = HashMap::new();

    for num in parsed {
        let count = counts.entry(num).or_insert(0);
        *count += 1;
    }

    let mut counts: Vec<(i32, i32)> = counts.into_iter().collect();
    counts.sort_by_key(|entry| std::cmp::Reverse(entry.1));

    let top_three = counts[0].0 * counts[1].0 * counts[2].0;

    println!("Part one: {top_three}");
}

fn parse(input: String) -> Vec<i32> {
    let mut parsed = Vec::new();

    let re = Regex::new(r"(\d+)").unwrap();

    for line in input.lines() {
        let (_, [capture]) = re.captures(line)
            .expect("No number on line!")
            .extract();
        let number: i32 = capture.parse().expect("Invalid number!");
        parsed.push(number);
    }

    parsed
}
