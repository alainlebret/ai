#include <array>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

constexpr int size = 26;

void check(bool valid)
{
    if (!valid) {
        throw std::runtime_error("Invalid learning trace. See the example README.");
    }
}

int read_label()
{
    std::string label;
    check(bool(std::cin >> label) && label.size() == 1
          && label[0] >= 'A' && label[0] <= 'Z');
    return label[0] - 'A';
}

int read_int(int minimum, int maximum)
{
    int value;
    check(bool(std::cin >> value) && value >= minimum && value <= maximum);
    return value;
}

double read_number()
{
    double value;
    check(bool(std::cin >> value) && std::isfinite(value));
    return value;
}

int main()
try {
    std::array<std::array<double, size>, size> q{};
    std::array<std::array<bool, size>, size> allowed{};
    const double alpha = read_number();
    const double gamma = read_number();
    check(alpha >= 0 && alpha <= 1 && gamma >= 0 && gamma <= 1);
    const int pair_count = read_int(1, size * size);
    for (int i = 0; i < pair_count; ++i) {
        const int state = read_label();
        const int action = read_label();
        check(!allowed[state][action]);
        allowed[state][action] = true;
    }

    std::cout << std::fixed << std::setprecision(3);
    const int step_count = read_int(0, 1000000);
    for (int i = 0; i < step_count; ++i) {
        const int state = read_label();
        const int action = read_label();
        const double reward = read_number();
        const int next = read_label();
        const bool terminal = read_int(0, 1) == 1;
        check(allowed[state][action]);

        double target = reward;
        if (!terminal) {
            // Count only allowed actions. Their best value can be negative.
            double best = -std::numeric_limits<double>::infinity();
            for (int a = 0; a < size; ++a) {
                if (allowed[next][a] && q[next][a] > best) {
                    best = q[next][a];
                }
            }
            check(std::isfinite(best));
            target += gamma * best;
        }
        // A terminal step uses only the reward. Update just the action taken.
        double& value = q[state][action];
        const double updated = value + alpha * (target - value);
        check(std::isfinite(target) && std::isfinite(updated));
        value = updated;
        std::cout << char('A' + state) << ' ' << char('A' + action)
                  << ": target=" << target << " q=" << value << '\n';
    }
    return 0;
} catch (const std::runtime_error& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
