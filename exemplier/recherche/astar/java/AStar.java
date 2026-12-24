import java.util.ArrayList;
import java.util.List;
import java.util.Locale;
import java.util.Scanner;

public class AStar {
    private static final int SIZE = 26;
    private static final int LIMIT = 1_000_000;
    private static final int INF = 1_000_000_000;

    private static class Node {
        boolean present;
        boolean closed;
        int heuristic;
        int cost = INF;
        int parent = -1;
        int order;
    }

    private static void check(boolean valid) {
        if (!valid) {
            throw new IllegalArgumentException("Invalid graph input. See the example README.");
        }
    }

    private static int readNode(Scanner input) {
        String label = input.next();
        check(label.length() == 1 && label.charAt(0) >= 'A' && label.charAt(0) <= 'Z');
        return label.charAt(0) - 'A';
    }

    private static int readInt(Scanner input, int minimum, int maximum) {
        int value = input.nextInt();
        check(value >= minimum && value <= maximum);
        return value;
    }

    public static void main(String[] args) {
        Scanner input = new Scanner(System.in).useLocale(Locale.ROOT);
        Node[] nodes = new Node[SIZE];
        int[][] edges = new int[SIZE][SIZE];
        for (int i = 0; i < SIZE; i++) {
            nodes[i] = new Node();
        }

        int start = readNode(input);
        int goal = readNode(input);
        int nodeCount = readInt(input, 1, SIZE);
        for (int i = 0; i < nodeCount; i++) {
            Node node = nodes[readNode(input)];
            check(!node.present);
            node.present = true;
            node.heuristic = readInt(input, 0, LIMIT);
        }
        check(nodes[start].present && nodes[goal].present && nodes[goal].heuristic == 0);

        int edgeCount = readInt(input, 0, SIZE * SIZE);
        for (int i = 0; i < edgeCount; i++) {
            int from = readNode(input);
            int to = readNode(input);
            int cost = readInt(input, 1, LIMIT);
            check(nodes[from].present && nodes[to].present && edges[from][to] == 0);
            // A consistent estimate lets us close a node for good.
            check(nodes[from].heuristic <= cost + nodes[to].heuristic);
            edges[from][to] = cost;
        }

        int nextOrder = 1;
        nodes[start].cost = 0;
        System.out.print("Expanded:");
        while (true) {
            int current = -1;
            int best = INF;
            // Scan the open nodes. Lower g + h wins, then earlier discovery.
            for (int i = 0; i < SIZE; i++) {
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
                System.out.println("\nPath: none\nCost: unreachable");
                return;
            }
            System.out.print(" " + (char) ('A' + current));
            if (current == goal) {
                break;
            }
            nodes[current].closed = true;
            // A cheaper route changes both g and the parent.
            for (int to = 0; to < SIZE; to++) {
                Node neighbor = nodes[to];
                if (edges[current][to] == 0 || neighbor.closed) {
                    continue;
                }
                int candidate = nodes[current].cost + edges[current][to];
                if (candidate < neighbor.cost) {
                    if (neighbor.cost == INF) {
                        neighbor.order = nextOrder++;
                    }
                    neighbor.cost = candidate;
                    neighbor.parent = current;
                }
            }
        }

        List<Character> path = new ArrayList<>();
        for (int node = goal; node != -1; node = nodes[node].parent) {
            path.add((char) ('A' + node));
        }
        System.out.print("\nPath:");
        for (char node : path.reversed()) {
            System.out.print(" " + node);
        }
        System.out.println("\nCost: " + nodes[goal].cost);
    }
}
