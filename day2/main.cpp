#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <ostream>
#include <string>
#include <fstream>

uint8_t get_steps(char curr, char target) {
    // roygbv ... roygbv ...
    uint8_t steps = 1;

    const char right = [&]() -> char {
        switch (curr) {
            case 'r': return 'o';
            case 'o': return 'y';
            case 'y': return 'g';
            case 'g': return 'b';
            case 'b': return 'v';
            case 'v': return 'r';
            default: exit(1);
        }
    }();

    if (right != target) {
        steps += get_steps(right, target);
    }

    return steps;
}

int main() {
    std::ifstream in("input.txt");
    if (!in) {
        std::cerr << "cannot open input.txt\n";
        return 1;
    }

    std::string command; std::getline(in, command);
    in.close();

    char curr = 'r';
    uint64_t steps = 0;

    for (char c : command) {
        steps += get_steps(curr, c);
        curr = c;
    }

    std::cout << "Puzzle 1: " << steps << std::endl;

    // Puzzle 2
    steps = command.length() * 6 - 5;
    std::cout << "Puzzle 2: " << steps << std::endl;

    return EXIT_SUCCESS;
}
