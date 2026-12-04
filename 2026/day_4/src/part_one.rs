pub fn solve(input: String) {
    let barcodes = parse(input);

    let mut count = 0;

    for barcode in barcodes {
        for pattern_len in 1..=barcode.len() {
            if pattern_len == barcode.len() {
                count += pattern_len;
                break;
            }
            
            let mut pattern = vec!['?'; pattern_len];

            let mut i_match = 0;

            for i in 0..barcode.len() {
                let pattern_char = i % pattern_len;

                if pattern[pattern_char] == barcode[i]
                        || pattern[pattern_char] == '?' {
                    pattern[pattern_char] = barcode[i];
                } else if barcode[i] != '?' {
                    break;
                }

                // println!("{pattern:?}");

                i_match += 1;
            }

            if i_match == barcode.len() {
                count += pattern_len;

                // println!("{pattern_len}");
                break;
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
