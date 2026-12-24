use std::io;
use std::str::SplitWhitespace;

const SIZE: usize = 26;

fn read_label(input: &mut SplitWhitespace<'_>) -> usize {
    let label = input.next().expect("Expected a state or action").as_bytes();
    assert!(label.len() == 1 && label[0].is_ascii_uppercase());
    usize::from(label[0] - b'A')
}

fn read_int(input: &mut SplitWhitespace<'_>, minimum: usize, maximum: usize) -> usize {
    let value = input
        .next()
        .expect("Expected an integer")
        .parse()
        .expect("Invalid integer");
    assert!((minimum..=maximum).contains(&value));
    value
}

fn read_number(input: &mut SplitWhitespace<'_>) -> f64 {
    let value: f64 = input
        .next()
        .expect("Expected a number")
        .parse()
        .expect("Invalid number");
    assert!(value.is_finite());
    value
}

fn name(label: usize) -> char {
    char::from(b'A' + label as u8)
}

fn main() {
    let text = io::read_to_string(io::stdin()).expect("Could not read the learning trace");
    let mut input = text.split_whitespace();
    let mut q = [[0.0; SIZE]; SIZE];
    let mut allowed = [[false; SIZE]; SIZE];
    let alpha = read_number(&mut input);
    let gamma = read_number(&mut input);
    assert!((0.0..=1.0).contains(&alpha) && (0.0..=1.0).contains(&gamma));
    let pair_count = read_int(&mut input, 1, SIZE * SIZE);
    for _ in 0..pair_count {
        let state = read_label(&mut input);
        let action = read_label(&mut input);
        assert!(!allowed[state][action]);
        allowed[state][action] = true;
    }

    let step_count = read_int(&mut input, 0, 1_000_000);
    for _ in 0..step_count {
        let state = read_label(&mut input);
        let action = read_label(&mut input);
        let reward = read_number(&mut input);
        let next = read_label(&mut input);
        let terminal = read_int(&mut input, 0, 1) == 1;
        assert!(allowed[state][action]);

        let mut target = reward;
        if !terminal {
            // Count only allowed actions. Their best value can be negative.
            let best = (0..SIZE)
                .filter(|&a| allowed[next][a])
                .map(|a| q[next][a])
                .reduce(f64::max)
                .expect("A nonterminal state needs an action");
            target += gamma * best;
        }
        // A terminal step uses only the reward. Update just the action taken.
        let value = &mut q[state][action];
        let updated = *value + alpha * (target - *value);
        assert!(target.is_finite() && updated.is_finite());
        *value = updated;
        println!(
            "{} {}: target={target:.3} q={updated:.3}",
            name(state),
            name(action)
        );
    }
}
