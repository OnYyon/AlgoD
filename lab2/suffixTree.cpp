#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

int letterIndex(char c) {
    if ('a' <= c && c <= 'z') return c - 'a';
    return -1;
}

class SuffixTree {
    static constexpr int terminal = 'z' - 'a' + 1;

    struct Node {
        int start, end;
        int suffixLink = 0;
        int children[terminal + 1] = {};
    };

    struct Point {
        int node = 0;
        int edge = 0;
        int length = 0;
    };

    std::vector<int> pattern;
    std::vector<Node> nodes;

    int addNode(int start, int end) {
        nodes.push_back({start, end});
        return nodes.size() - 1;
    }

    void followSuffixLink(Point& p) const {
        if (p.node != 0) {
            p.node = nodes[p.node].suffixLink;
        } else if (p.length > 0) {
            ++p.edge;
            --p.length;
        }

        skipCount(p);
    }

    void skipCount(Point& p) const {
        while (p.length > 0) {
            int next = nodes[p.node].children[pattern[p.edge]];
            int size = nodes[next].end - nodes[next].start;
            if (p.length < size) break;
            p.node = next;
            p.edge += size;
            p.length -= size;
        }
    }

    bool matchCharacter(Point& p, int symbol) const {
        int first = p.length == 0 ? symbol : pattern[p.edge];
        int next = nodes[p.node].children[first];
        if (next == 0) return false;

        int index = nodes[next].start + p.length;
        if (pattern[index] != symbol) return false;

        if (p.length == 0) p.edge = index;
        ++p.length;
        if (index + 1 == nodes[next].end) {
            p.node = next;
            p.length = 0;
        }
        return true;
    }

    int splitEdge(Point p) {
        if (p.length == 0) return p.node;

        int first = pattern[p.edge];
        int old = nodes[p.node].children[first];
        int start = nodes[old].start;
        int middle = addNode(start, start + p.length);
        nodes[p.node].children[first] = middle;
    
        nodes[old].start += p.length;
        nodes[middle].children[pattern[nodes[old].start]] = old;
        return middle;
    }

public:
    explicit SuffixTree(const std::string& sample) {
        for (char c : sample) {
            int symbol = letterIndex(c);
            if (symbol == -1) {
                throw std::invalid_argument("Expected a-z");
            }
            pattern.push_back(symbol);
        }
        pattern.push_back(terminal);
        int n = pattern.size();
        nodes.reserve(2 * pattern.size());
        addNode(0, 0);

        Point p;
        int remaining = 0;
        for (int i = 0; i < n; ++i) {
            ++remaining;
            int lastSplit = 0;
            while (remaining > 0) {
                int parent = p.node;
                if (matchCharacter(p, pattern[i])) {
                    if (lastSplit != 0) nodes[lastSplit].suffixLink = parent;
                    break;
                }

                int branch = splitEdge(p);
                int leaf = addNode(i, n);
                nodes[branch].children[pattern[i]] = leaf;

                if (lastSplit != 0) nodes[lastSplit].suffixLink = branch;
            
                lastSplit = branch == parent ? 0 : branch;

                --remaining;
                followSuffixLink(p);
            }
        }
    }

    std::vector<size_t> matchingStatistics(const std::string& text) const {
        Point p;
        size_t matched = 0;
        std::vector<size_t> ms(text.size());
        for (size_t i = 0; i < text.size(); ++i) {
            while (i + matched < text.size()) {
                int symbol = letterIndex(text[i + matched]);
                if (symbol == -1 || !matchCharacter(p, symbol)) break;
                ++matched;
            }
            ms[i] = matched;

            if (matched > 0) {
                followSuffixLink(p);
                --matched;
            }
        }
        return ms;
    }
};

std::vector<size_t> findOccurrences(const std::vector<size_t>& ms, size_t patternLength) {
    std::vector<size_t> positions;
    for (size_t i = 0; i < ms.size(); ++i) {
        if (ms[i] == patternLength) positions.push_back(i + 1);
    }

    if (patternLength == 0) positions.push_back(ms.size() + 1);
    return positions;
}

bool readLine(std::string& line) {
    if (!std::getline(std::cin, line)) return false;
    if (!line.empty() && line.back() == '\r') line.pop_back();
    return true;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string pattern, text;
    if (!readLine(pattern) || !readLine(text)) return 0;

    try {
        SuffixTree tree(pattern);
        auto ms = tree.matchingStatistics(text);
        for (size_t pos : findOccurrences(ms, pattern.size())) {
            std::cout << pos << '\n';
        }
    } catch (const std::invalid_argument&) {
        return 1;
    }
    return 0;
}
