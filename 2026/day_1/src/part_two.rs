use std::collections::HashMap;

pub fn solve(input: String) {
    let parsed = parse(input);
    let mut counts = HashMap::new();

    for num in parsed {
        let count = counts.entry(num).or_insert(0);
        *count += 1;
    }

    let mut counts: Vec<(i32, i32)> = counts.into_iter().collect();
    counts.sort_by_key(|entry| entry.1);

    let bottom_three = counts[0].0 * counts[1].0 * counts[2].0;

    println!("Part one: {bottom_three}");
}

fn parse(input: String) -> Vec<i32> {
    let mut parsed = Vec::new();

    for line in input.lines() {
        let number: i32 = line.trim().parse().expect("Invalid number!");
        parsed.push(number);
    }

    parsed
}
