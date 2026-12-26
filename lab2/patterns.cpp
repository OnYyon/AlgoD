#include <iostream>
#include <string>
#include <vector>

constexpr int alphabet = 'z' - 'a' + 1;

int letter(char c) {
    return c - 'a';
}

struct Node {
    int next[alphabet] = {};
    int link = 0;
    int count = 0;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int z;
    if (!(std::cin >> z)) return 0;

    std::vector<Node> tree(1);
    tree.reserve(1'000'001);
    std::vector<int> endNode(z);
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
    }

    std::vector<int> order{0};
    for (size_t i = 0; i < order.size(); ++i) {
        int v = order[i];
        int link = tree[v].link;
        for (int x = 0; x < alphabet; ++x) {
            int u = tree[v].next[x];
            if (u == 0) {
                tree[v].next[x] = tree[link].next[x];
            } else {
                if (v != 0) tree[u].link = tree[link].next[x];
                order.push_back(u);
            }
        }
    }

    std::string text;
    std::cin >> text;
    int v = 0;
    for (int i = 0; i < (int)text.size(); ++i) {
        v = tree[v].next[letter(text[i])];
        ++tree[v].count;
    }

    for (int i = (int)order.size() - 1; i > 0; --i) {
        int u = order[i];
        if (tree[u].count == 0) continue;
        int p = tree[u].link;
        tree[p].count += tree[u].count;
    }

    for (int i = 0; i < z; ++i) {
        std::cout << tree[endNode[i]].count << '\n';
    }
}
