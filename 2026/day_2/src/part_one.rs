pub fn solve(input: String) {
    let mut cur_pos = 0;

    for c in input.chars() {
        let mut diff = cur_pos % 6;
        diff = color_to_val(c) - diff;
        diff = diff + 6;
        diff = diff % 6;
        diff = if diff == 0 { 6 } else { diff };

        cur_pos += diff;
    }

    println!("Part one: {cur_pos}");
}

fn color_to_val(c: char) -> i32 {
    match c {
        'r' => 0,
        'o' => 1,
        'y' => 2,
        'g' => 3,
        'b' => 4,
        'v' => 5,
        _ => {
            panic!("invalid color char");
        }
    }
}
