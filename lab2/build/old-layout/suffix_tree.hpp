#pragma once

#include <stdexcept>
#include <string>
#include <vector>

inline int letterIndex(char c) {
    if ('a' <= c && c <= 'z') return c - 'a';
    if ('A' <= c && c <= 'Z') return c - 'A' + 26;
    return -1;
}

class SuffixTree final {
    static constexpr int terminal = 52;

    struct Node {
        int start, end;
        int link = 0; // Для пути cX ссылка ведёт к X. По умолчанию это корень.
        int children[terminal + 1] = {};
    };

    // После вершины node прочитаны length символов с позиции edge в образце.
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

    // Удаляем первую букву пути по ссылке или прямо на ребре от корня.
    void shift(Point& p) const {
        if (p.node != 0) {
            p.node = nodes[p.node].link;
        } else if (p.length > 0) {
            ++p.edge;
            --p.length;
        }

        // Остаток уже совпал. Пропускаем целые рёбра по их длинам.
        while (p.length > 0) {
            int next = nodes[p.node].children[pattern[p.edge]];
            int size = nodes[next].end - nodes[next].start;
            if (p.length < size) break;
            p.node = next;
            p.edge += size;
            p.length -= size;
        }
    }

    bool extend(Point& p, int symbol) const {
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

    int split(Point p) {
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
            if (symbol == -1) throw std::invalid_argument("Expected A-Z or a-z");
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
            int previous = 0;
            while (remaining > 0) {
                int parent = p.node;
                if (extend(p, pattern[i])) {
                    if (previous != 0) nodes[previous].link = parent;
                    break;
                }

                int branch = split(p);
                // Конец листа известен заранее. Фаза i читает только до позиции i.
                int leaf = addNode(i, n);
                nodes[branch].children[pattern[i]] = leaf;
                // Новая развилка задаёт ссылку для предыдущей на этой фазе.
                if (previous != 0) nodes[previous].link = branch;
                previous = branch == p.node ? 0 : branch;

                --remaining;
                shift(p);
            }
        }
    }

    std::vector<std::size_t> matchingStatistics(const std::string& text) const {
        Point p;
        std::size_t matched = 0;
        std::vector<std::size_t> ms(text.size());
        for (std::size_t i = 0; i < text.size(); ++i) {
            while (i + matched < text.size()) {
                std::size_t pos = i + matched;
                int symbol = letterIndex(text[pos]);
                if (symbol == -1 || !extend(p, symbol)) break;
                ++matched;
            }
            ms[i] = matched;
            // В позиции i + 1 уже совпадают последние matched - 1 букв.
            if (matched > 0) {
                shift(p);
                --matched;
            }
        }
        return ms;
    }
};

inline std::vector<std::size_t> findOccurrences(const std::vector<std::size_t>& ms,
                                                std::size_t patternLength) {
    std::vector<std::size_t> positions;
    for (std::size_t i = 0; i < ms.size(); ++i) {
        if (ms[i] == patternLength) positions.push_back(i + 1);
    }
    // Пустой образец встречается также после последней буквы.
    if (patternLength == 0) positions.push_back(ms.size() + 1);
    return positions;
}
