#include "suffix_tree.hpp"
#include <iostream>
#include <random>

void check(const std::string& pattern, const std::string& text) {
    auto ms = SuffixTree(pattern).matchingStatistics(text);
    std::vector<std::size_t> expected(text.size());
    std::vector<std::size_t> positions;
    for (std::size_t i = 0; i <= text.size(); ++i) {
        if (text.compare(i, pattern.size(), pattern) == 0) positions.push_back(i + 1);
        if (i == text.size()) break;
        for (std::size_t j = 0; j < pattern.size(); ++j) {
            std::size_t k = 0;
            while (i + k < text.size() && j + k < pattern.size()
                   && text[i + k] == pattern[j + k]) ++k;
            if (k > expected[i]) expected[i] = k;
        }
    }
    if (ms != expected || findOccurrences(ms, pattern.size()) != positions) {
        std::cerr << "Pattern: " << pattern << " Text: " << text << '\n';
        throw std::runtime_error("Mismatch");
    }
}

int main() {
    check("aba", "qababaz");
    check("aZ", "aZzaZ");
    check("abc", "XYZ");
    check("aaa", "aaaaa");
    check("banana", "ana");
    check("abc", "");
    check("", "abc");
    check("", "");
    check("abcabxabcd", "bcabxabcd abcabxabcd");
    std::mt19937 rng(42);
    for (int i = 0; i < 10000; ++i) {
        std::string pattern(rng() % 35, 'a');
        std::string text(rng() % 70, 'a');
        for (char& c : pattern) c = "abC"[rng() % 3];
        for (char& c : text) c = "abC"[rng() % 3];
        check(pattern, text);
    }
}
