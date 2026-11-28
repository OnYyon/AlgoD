#include <iostream>
#include <vector>

class SegmentTree {
private:
    int n;
    std::vector<int> tree;

    void pull(int v) {
        tree[v] = tree[2 * v] + tree[2 * v + 1];
    }

public:
    SegmentTree(int size) {
        n = 1;
        while (n < size) n <<= 1;
        tree.assign(2 * n, 0);
        for (int i = 0; i < size; ++i) {
            tree[n + i] = 1;
        }
        for (int i = n - 1; i >= 1; --i) {
            pull(i);
        }
    }

    void set(int idx, int val) {
        int v = n + idx;
        tree[v] = val;
        v >>= 1;
        while (v >= 1) {
            pull(v);
            v >>= 1;
        }
    }

    int find_kth(int k) {
        int v = 1;
        while (v < n) {
            int left_child = 2 * v;
            if (tree[left_child] >= k) {
                v = left_child;
            } else {
                k -= tree[left_child];
                v = left_child + 1;
            }
        }
        return v - n;
    }
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int n, q;
    std::cin >> n >> q;
    SegmentTree st(n);

    for (int it = 0; it < q; ++it) {
        std::string type;
        std::cin >> type;

        if (type == "sell") {
            int k;
            std::cin >> k;

            int idx = st.find_kth(k);
            st.set(idx, 0);
            std::cout << idx + 1 << "\n";
        } else if (type == "return") {
            int place;
            std::cin >> place;
            st.set(place - 1, 1);
        }
    }

    return 0;
}