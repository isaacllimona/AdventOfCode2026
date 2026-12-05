#include <iostream>
#include <fstream>
#include <map>

const char* INPUT_FILENAME{"input.txt"};
const char WAYPOINT_PATTERN[]{'r', 'o', 'y', 'g', 'b', 'v'};

class SolverPart1 {
public:
    SolverPart1() {
        int i = 0;
        for (char color : WAYPOINT_PATTERN)
            waypoint_positions[color] = i++;
        n_waypoints = i;
    }

    void add_waypoint(char waypoint) {
        int waypoint_position = waypoint_positions[waypoint];
        int aux = waypoint_position - last_waypoint_poisition;
        int waypoint_distance = aux > 0 ? aux : aux + n_waypoints;
        distance += waypoint_distance;
        last_waypoint_poisition = waypoint_position;
    }

    int get_distance() const {
        return distance;
    }

private:
    int distance{0};
    int last_waypoint_poisition{0};
    int n_waypoints;
    std::map<char, int> waypoint_positions;
};

class SolverPart2 {
public:
    void add_waypoint(char waypoint) {
        waypoint_counter[waypoint]++;
    }

    int solve() {
        const int n_waypoints = sizeof(WAYPOINT_PATTERN) / sizeof(WAYPOINT_PATTERN[0]);

        int distance = waypoint_counter[WAYPOINT_PATTERN[0]] * n_waypoints;  // moves from the first waypoint to itself
        int jump_dist = n_waypoints - 1;

        for (int i = n_waypoints - 1; i > 0; i--) {
            int count = waypoint_counter[WAYPOINT_PATTERN[i]];

            if (count == 0) jump_dist--;
            else {
                distance += jump_dist;  // move from the last waypoint
                distance += (count - 1) * n_waypoints;  // moves to the next waypoint with the same color
                jump_dist = n_waypoints - 1;
            }
        }

        return distance;
    }

private:
    std::map<char, int> waypoint_counter;
};

int main() {
    SolverPart1 solver1;
    SolverPart2 solver2;

    std::ifstream input_ifstream(INPUT_FILENAME);
    char next_waypoint;
    while (input_ifstream >> next_waypoint) {
        solver1.add_waypoint(next_waypoint);
        solver2.add_waypoint(next_waypoint);
    }

    std::cout << "Part 1: " << solver1.get_distance() << std::endl;
    std::cout << "Part 2: " << solver2.solve() << std::endl;

    return 0;
}
