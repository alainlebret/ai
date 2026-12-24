import java.util.Locale;
import java.util.Scanner;

public class QLearning {
    private static final int SIZE = 26;

    private static void check(boolean valid) {
        if (!valid) {
            throw new IllegalArgumentException("Invalid learning trace. See the example README.");
        }
    }

    private static int readLabel(Scanner input) {
        String label = input.next();
        check(label.length() == 1 && label.charAt(0) >= 'A' && label.charAt(0) <= 'Z');
        return label.charAt(0) - 'A';
    }

    private static int readInt(Scanner input, int minimum, int maximum) {
        int value = input.nextInt();
        check(value >= minimum && value <= maximum);
        return value;
    }

    private static double readNumber(Scanner input) {
        double value = input.nextDouble();
        check(Double.isFinite(value));
        return value;
    }

    public static void main(String[] args) {
        Scanner input = new Scanner(System.in).useLocale(Locale.ROOT);
        double[][] q = new double[SIZE][SIZE];
        boolean[][] allowed = new boolean[SIZE][SIZE];
        double alpha = readNumber(input);
        double gamma = readNumber(input);
        check(alpha >= 0 && alpha <= 1 && gamma >= 0 && gamma <= 1);
        int pairCount = readInt(input, 1, SIZE * SIZE);
        for (int i = 0; i < pairCount; i++) {
            int state = readLabel(input);
            int action = readLabel(input);
            check(!allowed[state][action]);
            allowed[state][action] = true;
        }

        int stepCount = readInt(input, 0, 1_000_000);
        for (int i = 0; i < stepCount; i++) {
            int state = readLabel(input);
            int action = readLabel(input);
            double reward = readNumber(input);
            int next = readLabel(input);
            boolean terminal = readInt(input, 0, 1) == 1;
            check(allowed[state][action]);

            double target = reward;
            if (!terminal) {
                // Count only allowed actions. Their best value can be negative.
                double best = Double.NEGATIVE_INFINITY;
                for (int a = 0; a < SIZE; a++) {
                    if (allowed[next][a] && q[next][a] > best) {
                        best = q[next][a];
                    }
                }
                check(Double.isFinite(best));
                target += gamma * best;
            }
            // A terminal step uses only the reward. Update just the action taken.
            double updated = q[state][action] + alpha * (target - q[state][action]);
            check(Double.isFinite(target) && Double.isFinite(updated));
            q[state][action] = updated;
            System.out.printf(Locale.ROOT, "%c %c: target=%.3f q=%.3f%n",
                    'A' + state, 'A' + action, target, updated);
        }
    }
}
