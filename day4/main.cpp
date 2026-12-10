#include <cstddef>
#include <cstdint>
#include <iostream>
#include <fstream>
#include <vector>

int check_split_collisions(std::string s, std::size_t width) {
    if (s.empty() || width == 0) return 0;
    std::size_t height = (s.size() + width - 1) / width;
    std::vector<std::vector<char>> grid(height, std::vector<char>(width));

    for (std::size_t i = 0; i < s.size(); ++i) {
        char ch = s[i];
        grid[(int)i / width][i % width] = ch;
    }

    char found;
    for (std::size_t i = 0; i < grid[0].size(); ++i) {
        found = '\0';
        for (std::size_t j = 0; j < grid.size(); ++j) {
            char cell = grid[j][i];

            if (cell == '\0') continue;
            if (cell == '?') continue;

            if (found == '\0') {
                found = cell;
                continue;
            }

            if (found == cell) continue;

            return true;
        }
    }

    return false;
}

int main() {
    uint64_t count = 0;

    std::ifstream in("input.txt");
    if (!in) {
        std::cerr << "cannot open input.txt\n";
        return 1;
    }

    std::string line;
    while(std::getline(in, line)) {
        uint32_t min_found = 0;
        for (size_t i = line.length(); i >= 1; --i) {
            if (!check_split_collisions(line, i)) min_found = i;
        }

        count += min_found;
    }

    std::cout << "Puzzle 1: " << count << std::endl;

    // Puzzle 2
    std::string big_string = "";
    in.clear(); in.seekg(0);
    while(std::getline(in, line)) big_string += line;
    count = 0;

    for (size_t i = big_string.length(); i >= 1; --i) {
        if (!check_split_collisions(big_string, i)) count = i;
    }

    std::cout << "Puzzle 2: " << count << std::endl;
}
