#include <iostream>
#include <string>
#include <vector>

class AVLTree {
private:
    struct Node {
        int val;
        int height;
        int size;
        int left;
        int right;

        Node(int v) : val(v), height(1), size(1), left(-1), right(-1) {}
    };

    std::vector<Node> tree;
    int root;

    int get_height(int v) const {
        return (v == -1) ? 0 : tree[v].height;
    }

    int get_size(int v) const {
        return (v == -1) ? 0 : tree[v].size;
    }

    void update(int v) {
        if (v != -1) {
            tree[v].height = 1 + std::max(get_height(tree[v].left), get_height(tree[v].right));
            tree[v].size = 1 + get_size(tree[v].left) + get_size(tree[v].right);
        }
    }

    int get_balance(int v) const {
        return (v == -1) ? 0 : get_height(tree[v].left) - get_height(tree[v].right);
    }

    int rotate_right(int y) {
        int x = tree[y].left;
        int T2 = tree[x].right;

        tree[x].right = y;
        tree[y].left = T2;

        update(y);
        update(x);
        return x;
    }

    int rotate_left(int x) {
        int y = tree[x].right;
        int T2 = tree[y].left;

        tree[y].left = x;
        tree[x].right = T2;

        update(x);
        update(y);
        return y;
    }

    int balance(int v) {
        update(v);
        int bf = get_balance(v);

        if (bf > 1) {
            if (get_balance(tree[v].left) < 0) {
                tree[v].left = rotate_left(tree[v].left);
            }
            return rotate_right(v);
        }
        if (bf < -1) {
            if (get_balance(tree[v].right) > 0) {
                tree[v].right = rotate_right(tree[v].right);
            }
            return rotate_left(v);
        }
        return v;
    }

    int insert_impl(int v, int x) {
        if (v == -1) {
            tree.push_back(Node(x));
            return tree.size() - 1;
        }

        if (x < tree[v].val) {
            tree[v].left = insert_impl(tree[v].left, x);
        } else if (x > tree[v].val) {
            tree[v].right = insert_impl(tree[v].right, x);
        } else {
            return v;
        }

        return balance(v);
    }

    int find_min(int v) const {
        while (v != -1 && tree[v].left != -1) {
            v = tree[v].left;
        }
        return v;
    }

    int delete_impl(int v, int x) {
        if (v == -1) return -1;

        if (x < tree[v].val) {
            tree[v].left = delete_impl(tree[v].left, x);
        } else if (x > tree[v].val) {
            tree[v].right = delete_impl(tree[v].right, x);
        } else {
            if (tree[v].left == -1 || tree[v].right == -1) {
                int temp = (tree[v].left != -1) ? tree[v].left : tree[v].right;
                if (temp == -1) {
                    v = -1;
                } else {
                    v = temp;
                }
            } else {
                int min_node = find_min(tree[v].right);
                tree[v].val = tree[min_node].val;
                tree[v].right = delete_impl(tree[v].right, tree[min_node].val);
            }
        }

        if (v == -1) return -1;
        return balance(v);
    }

    int kth_impl(int v, int k) const {
        int left_size = get_size(tree[v].left);
        if (k == left_size + 1) return tree[v].val;
        if (k <= left_size) return kth_impl(tree[v].left, k);
        return kth_impl(tree[v].right, k - left_size - 1);
    }

    int less_impl(int v, int x) const {
        if (v == -1) return 0;
        if (tree[v].val >= x) {
            return less_impl(tree[v].left, x);
        } else {
            return get_size(tree[v].left) + 1 + less_impl(tree[v].right, x);
        }
    }

public:
    AVLTree() : root(-1) {}

    void insert(int x) {
        root = insert_impl(root, x);
    }

    void remove(int x) {
        root = delete_impl(root, x);
    }

    int kth(int k) const {
        return kth_impl(root, k);
    }

    int less(int x) const {
        return less_impl(root, x);
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int m;
    std::cin >> m;
    AVLTree avl;

    for (int i = 0; i < m; ++i) {
        std::string op;
        std::cin >> op;
        if (op == "insert") {
            int x;
            std::cin >> x;
            avl.insert(x);
        } else if (op == "delete") {
            int x;
            std::cin >> x;
            avl.remove(x);
        } else if (op == "kth") {
            int k;
            std::cin >> k;
            std::cout << avl.kth(k) << '\n';
        } else if (op == "less") {
            int x;
            std::cin >> x;
            std::cout << avl.less(x) << '\n';
        }
    }

    return 0;
}
