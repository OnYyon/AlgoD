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
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q;
    if (!(std::cin >> q)) return 0;

    std::vector<Node> tree(1);
    tree.reserve(1'000'001);
    std::vector<int> operations;
    std::vector<std::string> texts;

    for (int i = 0; i < q; ++i) {
        std::string op, s;
        std::cin >> op;
        if (op == "scan") {
            texts.emplace_back();
            std::cin >> texts.back();
            operations.push_back(0);
            continue;
        }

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
        operations.push_back(op == "add" ? v : -v);
    }

    std::vector<int> order{0};
    order.reserve(tree.size());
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

    std::vector<char> active(tree.size());
    std::vector<int> count(tree.size());
    int scan = 0;
    for (int op : operations) {
        if (op > 0) {
            active[op] = 1;
        } else if (op < 0) {
            active[-op] = 0;
        } else {
            for (int v : order) {
                count[v] = active[v] + count[tree[v].link];
            }

            long long answer = 0;
            int v = 0;
            for (char c : texts[scan]) {
                v = tree[v].next[letter(c)];
                answer += count[v];
            }
            std::cout << answer << '\n';
            ++scan;
        }
    }
}
