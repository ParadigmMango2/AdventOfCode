pub fn solve(input: String) {
    let map = parse(input);

    let map_len = map.len();

    let mut count = 0;

    for square_len in 2..=map_len {
        for origin_row in 0..=(map_len-square_len) {
            for origin_col in 0..=(map_len-square_len) {
                if map[origin_row][origin_col] == '#'
                        && map[origin_row + square_len - 1][origin_col] == '#' 
                        && map[origin_row][origin_col + square_len - 1] == '#' 
                        && map[origin_row + square_len - 1][origin_col + square_len - 1] == '#' {
                    count += 1;
                }
            }
        }
    }

    println!("Part one: {count}");
}

fn parse(input: String) -> Vec<Vec<char>> {
    let mut map: Vec<Vec<char>> = Vec::new();

    for line in input.lines() {
        map.push(line.chars().collect());
    }

    map
}
