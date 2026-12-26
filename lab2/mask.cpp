#include <iostream>
#include <string>
#include <vector>

struct Node {
    int child = 0, sibling = 0;
    char letter = 0;
    int link = 0, output = 0;
    std::vector<int> ends;
};

int nextNode(const std::vector<Node>& tree, int v, char c) {
    for (int u = tree[v].child; u != 0; u = tree[u].sibling) {
        if (tree[u].letter == c) return u;
    }
    return 0;
}

int go(const std::vector<Node>& tree, int v, char c) {
    int u = nextNode(tree, v, c);
    while (u == 0 && v != 0) {
        v = tree[v].link;
        u = nextNode(tree, v, c);
    }
    return u;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string mask, text;
    if (!(std::cin >> mask >> text)) return 0;
    if (mask.size() > text.size()) {
        std::cout << "0 -1\n";
        return 0;
    }

    std::vector<Node> tree(1);
    int parts = 0;
    int v = 0;
    for (int i = 0; i < (int)mask.size(); ++i) {
        if (mask[i] == '?') {
            v = 0;
            continue;
        }
        int u = nextNode(tree, v, mask[i]);
        if (u == 0) {
            u = tree.size();
            tree.emplace_back();
            tree[u].letter = mask[i];
            tree[u].sibling = tree[v].child;
            tree[v].child = u;
        }
        v = u;
        if (i + 1 == (int)mask.size() || mask[i + 1] == '?') {
            tree[v].ends.push_back(i);
            ++parts;
        }
    }

    std::vector<int> order{0};
    for (size_t i = 0; i < order.size(); ++i) {
        int p = order[i];
        for (int u = tree[p].child; u != 0; u = tree[u].sibling) {
            if (p != 0) {
                int link = go(tree, tree[p].link, tree[u].letter);
                tree[u].link = link;
                tree[u].output = tree[link].ends.empty() ? tree[link].output : link;
            }
            order.push_back(u);
        }
    }

    std::vector<int> hits(text.size() - mask.size() + 1);
    v = 0;
    for (int i = 0; i < (int)text.size(); ++i) {
        v = go(tree, v, text[i]);
        for (int u = v; u != 0; u = tree[u].output) {
            for (int end : tree[u].ends) {
                int start = i - end;
                if (start >= 0 && start < (int)hits.size()) ++hits[start];
            }
        }
    }

    int count = 0, first = -1;
    for (int i = 0; i < (int)hits.size(); ++i) {
        if (hits[i] == parts) {
            if (first == -1) first = i;
            ++count;
        }
    }
    std::cout << count << ' ' << first << '\n';
}
