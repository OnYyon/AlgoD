#define main suffixTreeMain
#include "../suffixTree.cpp"
#undef main
#include <random>

void check(const std::string& pattern, const std::string& text) {
    auto ms = SuffixTree(pattern).matchingStatistics(text);
    std::vector<size_t> expected(text.size());
    std::vector<size_t> positions;
    for (size_t i = 0; i <= text.size(); ++i) {
        if (text.compare(i, pattern.size(), pattern) == 0) positions.push_back(i + 1);
        if (i == text.size()) break;
        for (size_t j = 0; j < pattern.size(); ++j) {
            size_t k = 0;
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
    std::vector<std::string> words{""};
    for (int i = 0; i < 255; ++i) {
        words.push_back(words[i]+"a");
        words.push_back(words[i]+"b");
    }
    for (const auto& pattern : words)
        for (const auto& text : words)
            check(pattern,text);
    std::cout << words.size()*words.size() << " passed\n";
}
