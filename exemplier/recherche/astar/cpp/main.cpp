#include <array>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

constexpr int size = 26;
constexpr int limit = 1000000;
constexpr int infinity = 1000000000;

struct Node {
    bool present = false;
    bool closed = false;
    int heuristic = 0;
    int cost = infinity;
    int parent = -1;
    int order = 0;
};

void check(bool valid)
{
    if (!valid) {
        throw std::runtime_error("Invalid graph input. See the example README.");
    }
}

int read_node()
{
    std::string name;
    check(bool(std::cin >> name) && name.size() == 1
          && name[0] >= 'A' && name[0] <= 'Z');
    return name[0] - 'A';
}

int read_int(int minimum, int maximum)
{
    int value;
    check(bool(std::cin >> value) && value >= minimum && value <= maximum);
    return value;
}

int main()
try {
    std::array<Node, size> nodes;
    std::array<std::array<int, size>, size> edges{};
    const int start = read_node();
    const int goal = read_node();
    const int node_count = read_int(1, size);
    for (int i = 0; i < node_count; ++i) {
        auto& node = nodes[read_node()];
        check(!node.present);
        node.present = true;
        node.heuristic = read_int(0, limit);
    }
    check(nodes[start].present && nodes[goal].present && nodes[goal].heuristic == 0);

    const int edge_count = read_int(0, size * size);
    for (int i = 0; i < edge_count; ++i) {
        const int from = read_node();
        const int to = read_node();
        const int cost = read_int(1, limit);
        check(nodes[from].present && nodes[to].present && edges[from][to] == 0);
        // A consistent estimate lets us close a node for good.
        check(nodes[from].heuristic <= cost + nodes[to].heuristic);
        edges[from][to] = cost;
    }

    int next_order = 1;
    nodes[start].cost = 0;
    std::cout << "Expanded:";
    for (;;) {
        int current = -1;
        int best = infinity;
        // Scan the open nodes. Lower g + h wins, then earlier discovery.
        for (int i = 0; i < size; ++i) {
            const auto& node = nodes[i];
            if (!node.present || node.closed || node.cost == infinity) {
                continue;
            }
            const int priority = node.cost + node.heuristic;
            if (current == -1 || priority < best
                || (priority == best && node.order < nodes[current].order)) {
                current = i;
                best = priority;
            }
        }
        if (current == -1) {
            std::cout << "\nPath: none\nCost: unreachable\n";
            return 0;
        }
        std::cout << ' ' << char('A' + current);
        if (current == goal) {
            break;
        }
        nodes[current].closed = true;
        // A cheaper route changes both g and the parent.
        for (int to = 0; to < size; ++to) {
            auto& neighbor = nodes[to];
            if (edges[current][to] == 0 || neighbor.closed) {
                continue;
            }
            const int candidate = nodes[current].cost + edges[current][to];
            if (candidate < neighbor.cost) {
                if (neighbor.cost == infinity) {
                    neighbor.order = next_order++;
                }
                neighbor.cost = candidate;
                neighbor.parent = current;
            }
        }
    }

    std::vector<char> path;
    for (int node = goal; node != -1; node = nodes[node].parent) {
        path.push_back(char('A' + node));
    }
    std::cout << "\nPath:";
    for (auto node = path.rbegin(); node != path.rend(); ++node) {
        std::cout << ' ' << *node;
    }
    std::cout << "\nCost: " << nodes[goal].cost << '\n';
    return 0;
} catch (const std::runtime_error& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
