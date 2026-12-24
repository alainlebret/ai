#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

enum { SIZE = 26, LIMIT = 1000000, INF = 1000000000 };

typedef struct {
    bool present;
    bool closed;
    int heuristic;
    int cost;
    int parent;
    int order;
} Node;

static void check(bool valid)
{
    if (!valid) {
        fputs("Invalid graph input. See the example README.\n", stderr);
        exit(EXIT_FAILURE);
    }
}

static int read_node(void)
{
    char name[3];
    check(scanf("%2s", name) == 1 && name[0] >= 'A' && name[0] <= 'Z'
          && name[1] == '\0');
    return name[0] - 'A';
}

static int read_int(int minimum, int maximum)
{
    char token[64];
    char *end;
    check(scanf("%63s", token) == 1);
    errno = 0;
    long value = strtol(token, &end, 10);
    check(errno == 0 && end != token && *end == '\0'
          && value >= minimum && value <= maximum);
    return (int)value;
}

int main(void)
{
    Node nodes[SIZE] = {0};
    int edges[SIZE][SIZE] = {{0}};
    int start = read_node();
    int goal = read_node();
    int node_count = read_int(1, SIZE);
    for (int i = 0; i < node_count; ++i) {
        int node = read_node();
        check(!nodes[node].present);
        nodes[node] = (Node){true, false, read_int(0, LIMIT), INF, -1, 0};
    }
    check(nodes[start].present && nodes[goal].present && nodes[goal].heuristic == 0);

    int edge_count = read_int(0, SIZE * SIZE);
    for (int i = 0; i < edge_count; ++i) {
        int from = read_node();
        int to = read_node();
        int cost = read_int(1, LIMIT);
        check(nodes[from].present && nodes[to].present && edges[from][to] == 0);
        // A consistent estimate lets us close a node for good.
        check(nodes[from].heuristic <= cost + nodes[to].heuristic);
        edges[from][to] = cost;
    }

    int next_order = 1;
    nodes[start].cost = 0;
    printf("Expanded:");
    for (;;) {
        int current = -1;
        int best = INF;
        // Scan the open nodes. Lower g + h wins, then earlier discovery.
        for (int i = 0; i < SIZE; ++i) {
            Node node = nodes[i];
            if (!node.present || node.closed || node.cost == INF) {
                continue;
            }
            int priority = node.cost + node.heuristic;
            if (current == -1 || priority < best
                || (priority == best && node.order < nodes[current].order)) {
                current = i;
                best = priority;
            }
        }
        if (current == -1) {
            puts("\nPath: none\nCost: unreachable");
            return EXIT_SUCCESS;
        }
        printf(" %c", 'A' + current);
        if (current == goal) {
            break;
        }
        nodes[current].closed = true;
        // Keep the new parent only when this route is cheaper.
        for (int to = 0; to < SIZE; ++to) {
            if (edges[current][to] == 0 || nodes[to].closed) {
                continue;
            }
            int candidate = nodes[current].cost + edges[current][to];
            if (candidate < nodes[to].cost) {
                if (nodes[to].cost == INF) {
                    nodes[to].order = next_order++;
                }
                nodes[to].cost = candidate;
                nodes[to].parent = current;
            }
        }
    }

    int path[SIZE];
    int length = 0;
    for (int node = goal; node != -1; node = nodes[node].parent) {
        path[length++] = node;
    }
    printf("\nPath:");
    while (length > 0) {
        printf(" %c", 'A' + path[--length]);
    }
    printf("\nCost: %d\n", nodes[goal].cost);
    return EXIT_SUCCESS;
}
