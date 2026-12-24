#include <errno.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

enum { SIZE = 26 };

static void check(bool valid)
{
    if (!valid) {
        fputs("Invalid learning trace. See the example README.\n", stderr);
        exit(EXIT_FAILURE);
    }
}

static int read_label(void)
{
    char label[3];
    check(scanf("%2s", label) == 1 && label[0] >= 'A' && label[0] <= 'Z'
          && label[1] == '\0');
    return label[0] - 'A';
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

static double read_number(void)
{
    double value;
    check(scanf("%lf", &value) == 1 && isfinite(value));
    return value;
}

int main(void)
{
    double q[SIZE][SIZE] = {{0}};
    bool allowed[SIZE][SIZE] = {{false}};
    double alpha = read_number();
    double gamma = read_number();
    check(alpha >= 0 && alpha <= 1 && gamma >= 0 && gamma <= 1);
    int pair_count = read_int(1, SIZE * SIZE);
    for (int i = 0; i < pair_count; ++i) {
        int state = read_label();
        int action = read_label();
        check(!allowed[state][action]);
        allowed[state][action] = true;
    }

    int step_count = read_int(0, 1000000);
    for (int i = 0; i < step_count; ++i) {
        int state = read_label();
        int action = read_label();
        double reward = read_number();
        int next = read_label();
        bool terminal = read_int(0, 1) == 1;
        check(allowed[state][action]);

        double target = reward;
        if (!terminal) {
            // Count only allowed actions. Their best value can be negative.
            double best = -INFINITY;
            for (int a = 0; a < SIZE; ++a) {
                if (allowed[next][a] && q[next][a] > best) {
                    best = q[next][a];
                }
            }
            check(isfinite(best));
            target += gamma * best;
        }
        // A terminal step uses only the reward. Update just the action taken.
        double updated = q[state][action] + alpha * (target - q[state][action]);
        check(isfinite(target) && isfinite(updated));
        q[state][action] = updated;
        printf("%c %c: target=%.3f q=%.3f\n", 'A' + state, 'A' + action, target, updated);
    }
    return EXIT_SUCCESS;
}
