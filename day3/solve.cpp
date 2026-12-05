#include <iostream>
#include <fstream>
#include <stdexcept>
#include <vector>

typedef std::vector<std::vector<bool>> tree_map_t;
struct Pos {
    int i, j;
};

const char input_filename[]{"input.txt"};

int count_tree_squares_aligned(const tree_map_t &map) {
    int count = 0;
    std::vector<int> trees_in_row;

    for (int i = 0; i < map.size(); i++) {
        for (int j = 0; j < map[i].size(); j++) {
            if (map[i][j]) {
                for (int left_col : trees_in_row) {
                    auto side_len = j - left_col;
                    auto bottom_row = i + side_len;
                    if (bottom_row < map.size() && map[bottom_row][left_col] && map[bottom_row][j]) {
                        count++;
                    }
                }
                trees_in_row.push_back(j);
            }
        }
        trees_in_row.clear();
    }

    return count;
}

int count_tree_squares_rotated(const tree_map_t &map) {
    int count = 0;
    std::vector<Pos> tree_positions;

    for (int i = 0; i < map.size(); i++) {
        for (int j = 0; j < map[i].size(); j++) {
            if (map[i][j]) {
                for (auto top_left : tree_positions) {
                    if (top_left.j >= j) continue; // consider only trees to the left

                    int di = i - top_left.i;
                    int dj = j - top_left.j;
                    Pos bottom_left{top_left.i + dj, top_left.j - di};
                    Pos bottom_right{i + dj, j - di};

                    if (bottom_left.j >= 0 && bottom_right.i < map.size() &&
                        map[bottom_right.i][bottom_right.j] && map[bottom_left.i][bottom_left.j]) {
                            count++;
                        }
                }
                tree_positions.push_back({i, j});
            }
        }
    }

    return count;
}

int main() {
    tree_map_t map;
    std::ifstream input_file(input_filename);
    std::string in_string;
    int row_cnt = 0;
    while (input_file >> in_string) {
        if (!in_string.empty()) {
            map.push_back({});
            for (char in_char : in_string) {
                if (in_char == '#') map[row_cnt].push_back(true);
                else if (in_char == '.') map[row_cnt].push_back(false);
                else throw std::runtime_error("Bad input");
            }
            row_cnt++;
        }
    }

    int tree_square_count = count_tree_squares_aligned(map);
    std::cout << "The map contains " << tree_square_count << " grid-aligned squares" << std::endl;

    int tree_square_rotated_count = count_tree_squares_rotated(map);
    std::cout << "And " << tree_square_rotated_count << " squares in any rotation" << std::endl;
}
