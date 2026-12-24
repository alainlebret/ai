use std::io;
use std::str::SplitWhitespace;

const SIZE: usize = 26;
const LIMIT: i32 = 1_000_000;
const INF: i32 = 1_000_000_000;

#[derive(Clone, Copy)]
struct Node {
    present: bool,
    closed: bool,
    heuristic: i32,
    cost: i32,
    parent: Option<usize>,
    order: usize,
}

fn read_node(input: &mut SplitWhitespace<'_>) -> usize {
    let name = input.next().expect("Expected a node label").as_bytes();
    assert!(name.len() == 1 && name[0].is_ascii_uppercase());
    usize::from(name[0] - b'A')
}

fn read_int(input: &mut SplitWhitespace<'_>, minimum: i32, maximum: i32) -> i32 {
    let value = input
        .next()
        .expect("Expected an integer")
        .parse()
        .expect("Invalid integer");
    assert!((minimum..=maximum).contains(&value));
    value
}

fn name(node: usize) -> char {
    char::from(b'A' + node as u8)
}

fn main() {
    let text = io::read_to_string(io::stdin()).expect("Could not read the graph");
    let mut input = text.split_whitespace();
    let mut nodes = [Node {
        present: false,
        closed: false,
        heuristic: 0,
        cost: INF,
        parent: None,
        order: 0,
    }; SIZE];
    let mut edges = [[0; SIZE]; SIZE];
    let start = read_node(&mut input);
    let goal = read_node(&mut input);
    let node_count = read_int(&mut input, 1, SIZE as i32);
    for _ in 0..node_count {
        let node = &mut nodes[read_node(&mut input)];
        assert!(!node.present);
        node.present = true;
        node.heuristic = read_int(&mut input, 0, LIMIT);
    }
    assert!(nodes[start].present && nodes[goal].present && nodes[goal].heuristic == 0);

    let edge_count = read_int(&mut input, 0, (SIZE * SIZE) as i32);
    for _ in 0..edge_count {
        let from = read_node(&mut input);
        let to = read_node(&mut input);
        let cost = read_int(&mut input, 1, LIMIT);
        assert!(nodes[from].present && nodes[to].present && edges[from][to] == 0);
        // A consistent estimate lets us close a node for good.
        assert!(nodes[from].heuristic <= cost + nodes[to].heuristic);
        edges[from][to] = cost;
    }

    let mut next_order = 1;
    nodes[start].cost = 0;
    print!("Expanded:");
    loop {
        // Scan the open nodes. Lower g + h wins, then earlier discovery.
        let candidate = (0..SIZE)
            .filter(|&i| nodes[i].present && !nodes[i].closed && nodes[i].cost != INF)
            .min_by_key(|&i| (nodes[i].cost + nodes[i].heuristic, nodes[i].order));
        let Some(current) = candidate else {
            println!("\nPath: none\nCost: unreachable");
            return;
        };
        print!(" {}", name(current));
        if current == goal {
            break;
        }
        nodes[current].closed = true;
        let current_cost = nodes[current].cost;
        // A cheaper route changes both g and the parent.
        for (to, neighbor) in nodes.iter_mut().enumerate() {
            let step = edges[current][to];
            if step == 0 || neighbor.closed {
                continue;
            }
            let route_cost = current_cost + step;
            if route_cost < neighbor.cost {
                if neighbor.cost == INF {
                    neighbor.order = next_order;
                    next_order += 1;
                }
                neighbor.cost = route_cost;
                neighbor.parent = Some(current);
            }
        }
    }

    let mut path = Vec::new();
    let mut current = Some(goal);
    while let Some(node) = current {
        path.push(name(node));
        current = nodes[node].parent;
    }
    print!("\nPath:");
    for node in path.iter().rev() {
        print!(" {node}");
    }
    println!("\nCost: {}", nodes[goal].cost);
}
