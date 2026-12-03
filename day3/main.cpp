#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <fstream>
#include <vector>

uint8_t check_grid(const std::vector<std::vector<uint8_t>>& grid, size_t start_x, size_t start_y, size_t size) {
    if (grid[start_y][start_x] == 1 &&
        grid[start_y + size][start_x] == 1 &&
        grid[start_y][start_x + size] == 1 &&
        grid[start_y + size][start_x + size] == 1) return 1;
    return 0;
}

bool in_bounds(int r, int c, int rows, int cols) {
    return r >= 0 && r < rows && c >= 0 && c < cols;
}

int main() {
    std::vector<std::vector<uint8_t>> grid;
    uint64_t count = 0;

    std::ifstream in("input.txt");
    if (!in) {
        std::cerr << "cannot open input.txt\n";
        return 1;
    }

    std::string line;
    while(std::getline(in, line)) {
        std::vector<uint8_t> row;
        for (char c : line) {
            if (c == '#') row.push_back(1);
            else if (c == '.') row.push_back(0);
        }

        if (!row.empty()) grid.push_back(std::move(row));
    }
    in.close();
    uint16_t max_index = std::min(grid.size(), grid[0].size()) - 1;

    for (size_t r = 0; r < grid.size(); ++r) {
        for (size_t c = 0; c < grid[r].size(); ++c) {
            for (size_t i = 1; r + i < grid.size() && c + i < grid[r].size(); ++i) {
                count += check_grid(grid, c, r, i);
            }
        }
    }

    std::cout << "Puzzle 1: " << count << std::endl;


    // Puzzle 2 stuff
    int rows = static_cast<int>(grid.size());
    int cols = static_cast<int>(grid[0].size());
    count = 0;

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (grid[r][c] == 0) continue;

            for (int dr = 0; r + dr < rows; ++dr) {
                for (int dc = 1; c + dc < cols; ++dc) {
                    int r2 = r + dr,      c2 = c + dc;
                    int r3 = r + dr + dc, c3 = c + dc - dr;
                    int r4 = r + dc,      c4 = c - dr;

                    if (in_bounds(r3, c3, rows, cols) && in_bounds(r4, c4, rows, cols)) {
                        if (grid[r2][c2] == 1 && grid[r3][c3] == 1 && grid[r4][c4] == 1) {
                            ++count;
                        }
                    }
                }
            }
        }
    }

    std::cout << "Puzzle 2: " << count << std::endl;

    return EXIT_SUCCESS;
}
