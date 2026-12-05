use regex::Regex;

use memoize::memoize;

pub fn solve(input: String) {
    let buttons = parse(input);
    let mut possible_values: Vec<i32> = Vec::new();

    dfs(0, 20, 0, &buttons, &mut possible_values);

    println!("Placeholder for part two.  Input: {possible_values:?}");
    println!("Placeholder for part two.  Input: {buttons:?}");

    let sum: i32 = possible_values.iter().sum();
    println!("Part two: {}", sum);
}

#[memoize(Ignore: buttons, Ignore: possible_values)]
fn dfs(depth: i32, max_depth: i32, value: i32, buttons: &Vec<String>, possible_values: &mut Vec<i32>) {
    if depth == max_depth {
        return
    }

    for button in buttons {
        let mut mut_val = value;

        run_button(button, &mut mut_val);

        if mut_val > 9999 {
            continue;
        }

        if !possible_values.contains(&mut_val) {
            possible_values.push(mut_val);
        }

        dfs(depth + 1, max_depth, mut_val.clone(), &buttons, possible_values);
    }
}

fn run_button(button: &String, value: &mut i32) {
    if button.len() == 3 {
        *value *= 10;
        *value += button.chars().nth(1).unwrap().to_digit(10).unwrap() as i32;
    } else if button.chars().nth(1).unwrap() == 'b' {
        *value /= 10;
    } else if button == "[oct]" {
        let oct_str = format!("{value:o}");
        *value = oct_str.parse().unwrap();
    } else if button.chars().nth(1).unwrap() == '*' {
        let op_num = button.chars().nth(2).unwrap().to_digit(10).unwrap() as i32;
        *value *= op_num;
    } else if button.chars().nth(1).unwrap() == '/' {
        let op_num = button.chars().nth(2).unwrap().to_digit(10).unwrap() as i32;
        *value /= op_num;
    } else if button.chars().nth(2).unwrap() == '-' {
        let from_num = button.chars().nth(1).unwrap();
        let to_num = button.chars().nth(4).unwrap();

        let num_str = format!("{value}");
        let new_str: String = num_str.chars().map(|c| { if c == from_num { to_num } else { c }}).collect();
        *value = new_str.parse().unwrap();
    } else {
        panic!("button invalid");
    }
}

// \[[\d\w\*\/\->]*\]

fn parse(input: String) -> Vec<String> {
    // let mut parsed = Vec::new();

    let re = Regex::new(r"(\[[\d\w\*\/\->]*\])").unwrap();

    // for line in input.lines() {
    //     let (_, [capture]) = re.captures(line)
    //         .expect("No match on line!")
    //         .extract();
    //     parsed.push(capture.to_string());
    // }

    re.find_iter(&input)
        .map(|cap| cap.as_str().to_string())
        .collect()
}
