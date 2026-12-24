import math
import sys

SIZE = 26


def check(valid):
    if not valid:
        raise ValueError("Invalid learning trace. See the example README.")


def read_label(tokens):
    label = next(tokens)
    check(len(label) == 1 and "A" <= label <= "Z")
    return ord(label) - ord("A")


def read_int(tokens, minimum, maximum):
    value = int(next(tokens))
    check(minimum <= value <= maximum)
    return value


def read_number(tokens):
    value = float(next(tokens))
    check(math.isfinite(value))
    return value


def name(label):
    return chr(ord("A") + label)


def main():
    tokens = iter(sys.stdin.read().split())
    q = [[0.0] * SIZE for _ in range(SIZE)]
    allowed = [[False] * SIZE for _ in range(SIZE)]
    alpha = read_number(tokens)
    gamma = read_number(tokens)
    check(0 <= alpha <= 1 and 0 <= gamma <= 1)
    for _ in range(read_int(tokens, 1, SIZE * SIZE)):
        state = read_label(tokens)
        action = read_label(tokens)
        check(not allowed[state][action])
        allowed[state][action] = True

    for _ in range(read_int(tokens, 0, 1_000_000)):
        state = read_label(tokens)
        action = read_label(tokens)
        reward = read_number(tokens)
        next_state = read_label(tokens)
        terminal = read_int(tokens, 0, 1) == 1
        check(allowed[state][action])

        target = reward
        if not terminal:
            # Count only allowed actions. Their best value can be negative.
            best = max(
                (value for a, value in enumerate(q[next_state]) if allowed[next_state][a]),
                default=-math.inf,
            )
            check(math.isfinite(best))
            target += gamma * best
        # A terminal step uses only the reward. Update just the action taken.
        previous = q[state][action]
        updated = previous + alpha * (target - previous)
        check(math.isfinite(target) and math.isfinite(updated))
        q[state][action] = updated
        print(f"{name(state)} {name(action)}: target={target:.3f} q={updated:.3f}")


if __name__ == "__main__":
    main()
