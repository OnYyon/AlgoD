#include <iostream>
#include <string>
#include <vector>

int letter(char c) {
    if (c == 'A') return 0;
    if (c == 'C') return 1;
    if (c == 'G') return 2;
    return 3;
}

struct Node {
    int next[4] = {};
    int link = 0;
    int count = 0;
    int firstEnd = -1;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int z;
    if (!(std::cin >> z)) return 0;

    std::vector<Node> tree(1);
    std::vector<int> endNode(z), length(z);
    for (int i = 0; i < z; ++i) {
        std::string s;
        std::cin >> s;
        int v = 0;
        for (char c : s) {
            int x = letter(c);
            if (tree[v].next[x] == 0) {
                tree[v].next[x] = tree.size();
                tree.emplace_back();
            }
            v = tree[v].next[x];
        }
        endNode[i] = v;
        length[i] = s.size();
    }

    std::vector<int> order{0};
    for (size_t i = 0; i < order.size(); ++i) {
        int v = order[i];
        int link = tree[v].link;
        for (int x = 0; x < 4; ++x) {
            int u = tree[v].next[x];
            if (u == 0) {
                tree[v].next[x] = tree[link].next[x];
            } else {
                if (v != 0) tree[u].link = tree[link].next[x];
                order.push_back(u);
            }
        }
    }

    std::string genome;
    std::cin >> genome;
    int v = 0;
    for (int i = 0; i < (int)genome.size(); ++i) {
        v = tree[v].next[letter(genome[i])];
        ++tree[v].count;
        if (tree[v].firstEnd == -1) tree[v].firstEnd = i;
    }

    for (int i = (int)order.size() - 1; i > 0; --i) {
        int u = order[i];
        if (tree[u].count == 0) continue;
        int p = tree[u].link;
        tree[p].count += tree[u].count;
        if (tree[p].firstEnd == -1 || tree[u].firstEnd < tree[p].firstEnd) {
            tree[p].firstEnd = tree[u].firstEnd;
        }
    }

    for (int i = 0; i < z; ++i) {
        const Node& node = tree[endNode[i]];
        if (node.count == 0) {
            std::cout << "0 -1\n";
        } else {
            std::cout << node.count << ' ' << node.firstEnd - length[i] + 1 << '\n';
        }
    }
}
