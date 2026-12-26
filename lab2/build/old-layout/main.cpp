#include "suffix_tree.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string sample, text;
    if (!getline(std::cin, sample) || !getline(std::cin, text)) return 0;
    try {
        SuffixTree tree(sample);
        auto ms = tree.matchingStatistics(text);
        for (auto pos : findOccurrences(ms, sample.size())) {
            std::cout << pos << '\n';
        }
    } catch (const std::invalid_argument& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
