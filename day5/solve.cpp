#include <iostream>
#include <set>
#include <vector>
#include <queue>
#include <functional>

typedef std::function<int(int)> FancyButton;

FancyButton Append(int a) {
    return [a](int current) { return (current * 10) + a; };
}

FancyButton Multiply(int a) {
    return [a](int current) { return current * a; };
}

FancyButton Divide(int a) {
    return [a](int current) { return current / a; };
}


FancyButton Replace(int a, int b) {
    return [a, b](int current) {
        int result = 0;
        int result_digit_mask = 1;

        do {  // Do at least one loop to handle input 0
            int digit = current % 10;
            result += result_digit_mask * (digit == a ? b : digit);

            current /= 10;
            result_digit_mask *= 10;
        } while (current > 0);

        return result;
    };
}

FancyButton Oct() {
    return [](int current) {
        int result = 0;
        int result_digit_mask = 1;

        while (current > 0) {
            result += result_digit_mask * (current & 0x7);
            current >>= 3;
            result_digit_mask *= 10;
        }

        return result;
    };
}

FancyButton Bksp() {
    return [](int current) { return current / 10; };
}


int main() {
    std::vector<FancyButton> buttons{
        Oct(), Replace(1, 9), Multiply(9), Multiply(5), Divide(3), Append(6), Bksp(), Append(9), Replace(0, 2)
    };

    // Part 1
    {
        int sum = 0;
        std::set<int> visited{0};
        std::vector<int> prev_list{0}, next_list;

        for (int _ = 0; _ < 3; _++) {
            for (const auto &button : buttons) {
                for (int prev : prev_list) {
                    int result = button(prev);
                    if (visited.count(result) == 0) {
                        sum += result;
                        next_list.push_back(result);
                        visited.insert(result);

                        std::cout << result << ", ";
                    }
                }
            }

            prev_list = std::move(next_list);
            next_list.clear();
        }

        std::cout << std::endl << sum << std::endl;
    }

    // Part 2
    {
        int sum = 0;
        std::set<int> visited{0};
        std::queue<int> visit_queue;
        visit_queue.push(0);

        for (; !visit_queue.empty(); visit_queue.pop()) {
            int prev = visit_queue.front();
            for (const auto &button : buttons) {
                int result = button(prev);
                if (result <= 9999 && visited.count(result) == 0) {
                    sum += result;
                    visit_queue.push(result);
                    visited.insert(result);

                    std::cout << result << ", ";
                }
            }
        }

        std::cout << std::endl << sum << std::endl;
    }
}
