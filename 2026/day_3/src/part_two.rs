pub fn solve(input: String) {
    let map = parse(input);

    let map_len = map.len();

    let mut count = 0;

    for square_len in 2..=map_len {
        for origin_row in 0..=(map_len-square_len) {
            for origin_col in 0..=(map_len-square_len) {
                let offset_max = square_len - 2;

                for offset in 0..=offset_max {
                    if map[origin_row][origin_col + offset] == '#'
                            && map[origin_row + square_len - 1 - offset][origin_col] == '#' 
                            && map[origin_row + offset][origin_col + square_len - 1] == '#' 
                            && map[origin_row + square_len - 1][origin_col + square_len - 1 - offset] == '#' {
                        count += 1;
                    }
                }
            }
        }
    }

    println!("Part two: {count}");
}

fn parse(input: String) -> Vec<Vec<char>> {
    let mut map: Vec<Vec<char>> = Vec::new();

    for line in input.lines() {
        map.push(line.chars().collect());
    }

    map
}
