use std::{env, fs, process};

mod part_one;
mod part_two;


enum Part {
    One,
    Two,
    All,
}

struct Args {
    part: Part,
    input_file: String,
}


fn main() {
    let args = get_args();

    run(args);

    println!("Program complete.");
}


fn get_args() -> Args {
    let raw_args: Vec<String> = env::args().collect();

    if raw_args.len() < 3 {
        eprintln!("Not enough arguments!");
        process::exit(1);
    }

    let part = match raw_args[1].as_str() {
        "part_1" => Part::One,
        "part_2" => Part::Two,
        "all" => Part::All,
        _ => {
            eprintln!("Part argument is not valid!");
            process::exit(1);
        },
    };
    let input_file = raw_args[2].clone();

    Args { part, input_file }
}


fn run(args: Args) {
    let input = get_input(&args.input_file);

    match args.part {
        Part::One => part_one::solve(input),
        Part::Two => part_two::solve(input),
        Part::All => {
            part_one::solve(input.clone());
            part_two::solve(input);
        },
    }
}


fn get_input(input_file: &String) -> String {
    let input_path = format!("input/{}.txt", input_file);

    let Ok(input) = fs::read_to_string(input_path) else {
        eprintln!("Input file is not valid!");
        process::exit(1);
    };

    input
}
