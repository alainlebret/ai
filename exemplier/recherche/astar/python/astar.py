from dataclasses import dataclass
import sys

SIZE = 26
LIMIT = 1_000_000
INF = 1_000_000_000


@dataclass
class Node:
    present: bool = False
    closed: bool = False
    heuristic: int = 0
    cost: int = INF
    parent: int | None = None
    order: int = 0


def check(valid):
    if not valid:
        raise ValueError("Invalid graph input. See the example README.")


def read_node(tokens):
    name = next(tokens)
    check(len(name) == 1 and "A" <= name <= "Z")
    return ord(name) - ord("A")


def read_int(tokens, minimum, maximum):
    value = int(next(tokens))
    check(minimum <= value <= maximum)
    return value


def name(node):
    return chr(ord("A") + node)


def main():
    tokens = iter(sys.stdin.read().split())
    nodes = [Node() for _ in range(SIZE)]
    edges = [[0] * SIZE for _ in range(SIZE)]
    start = read_node(tokens)
    goal = read_node(tokens)
    for _ in range(read_int(tokens, 1, SIZE)):
        node = nodes[read_node(tokens)]
        check(not node.present)
        node.present = True
        node.heuristic = read_int(tokens, 0, LIMIT)
    check(nodes[start].present and nodes[goal].present and nodes[goal].heuristic == 0)

    for _ in range(read_int(tokens, 0, SIZE * SIZE)):
        source = read_node(tokens)
        target = read_node(tokens)
        cost = read_int(tokens, 1, LIMIT)
        check(nodes[source].present and nodes[target].present and not edges[source][target])
        # A consistent estimate lets us close a node for good.
        check(nodes[source].heuristic <= cost + nodes[target].heuristic)
        edges[source][target] = cost

    next_order = 1
    nodes[start].cost = 0
    expanded = []
    while True:
        # Scan the open nodes. Lower g + h wins, then earlier discovery.
        open_nodes = (
            i for i, node in enumerate(nodes)
            if node.present and not node.closed and node.cost != INF
        )
        current = min(
            open_nodes,
            key=lambda i: (nodes[i].cost + nodes[i].heuristic, nodes[i].order),
            default=None,
        )
        if current is None:
            print("Expanded:", *expanded)
            print("Path: none\nCost: unreachable")
            return
        expanded.append(name(current))
        if current == goal:
            break
        nodes[current].closed = True
        # A cheaper route changes both g and the parent.
        for target, step in enumerate(edges[current]):
            neighbor = nodes[target]
            if step == 0 or neighbor.closed:
                continue
            candidate = nodes[current].cost + step
            if candidate < neighbor.cost:
                if neighbor.cost == INF:
                    neighbor.order = next_order
                    next_order += 1
                neighbor.cost = candidate
                neighbor.parent = current

    path = []
    current = goal
    while current is not None:
        path.append(name(current))
        current = nodes[current].parent
    print("Expanded:", *expanded)
    print("Path:", *reversed(path))
    print("Cost:", nodes[goal].cost)


if __name__ == "__main__":
    main()
