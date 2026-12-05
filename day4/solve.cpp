#include <iostream>
#include <fstream>
#include <vector>

const char input_filename[]{"input.txt"};

bool check_sequence_length(const std::string &barcode, int seq_len) {
    std::vector<char> instruction_seq;

    for (int i = 0; i < seq_len; i++) instruction_seq.push_back(barcode[i]);
    for (int barcode_idx = seq_len; barcode_idx < barcode.size(); barcode_idx++) {
        int seq_idx = barcode_idx % seq_len;
        if (instruction_seq[seq_idx] == '?') {
            instruction_seq[seq_idx] = barcode[barcode_idx];
        }
        else if (barcode[barcode_idx] != '?' && instruction_seq[seq_idx] != barcode[barcode_idx]) {
            return false;
        }
    }

    return true;
}

int find_number_of_instructions_to_print_barcode(const std::string &barcode) {
    for (int seq_len = 1; seq_len < barcode.size(); seq_len++) {
        if (check_sequence_length(barcode, seq_len))
            return seq_len;
    }
    return barcode.size();
}

int main() {
    int total_instructions_part1 = 0;
    std::string long_barcode;  // single long barcode for part 2

    std::string in_barcode;
    std::ifstream in_file(input_filename);

    while (in_file >> in_barcode) {
        total_instructions_part1 += find_number_of_instructions_to_print_barcode(in_barcode);
        long_barcode += in_barcode;
    }

    std::cout << total_instructions_part1 << std::endl;

    int total_instruction_part2 = find_number_of_instructions_to_print_barcode(long_barcode);
    std::cout << total_instruction_part2 << std::endl;
}
