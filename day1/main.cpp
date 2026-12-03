#include <algorithm>
#include <fstream>
#include <iostream>
#include <unordered_map>
#include <vector>

int main() {
    std::ifstream in("input.txt");
    if (!in) return 1;

    std::unordered_map<int, int> counts;
    for (int x; in >> x; ) {
        ++counts[x];
    }

    // Copy to a vector and sort by frequency (lowest to highest)
    std::vector<std::pair<int, int>> items(counts.begin(), counts.end());
    std::sort(items.begin(), items.end(), [](auto a, auto b) {
        return a.second < b.second;
    });

    long long top3 = 1, bottom3 = 1;
    std::size_t n = std::min<std::size_t>(3, items.size());

    for (std::size_t i = 0; i < n; ++i) {
        bottom3 *= items[i].first;                    // first 3 (lowest frequency)
        top3    *= items[items.size() - 1 - i].first; // last 3 (highest frequency)
    }

    std::cout << "First Puzzle result: "  << (n ? top3 : 0)    << '\n';
    std::cout << "Second Puzzle result: " << (n ? bottom3 : 0) << '\n';
}
