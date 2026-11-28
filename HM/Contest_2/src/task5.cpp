#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

struct Node {
    int len;
    int pref;
    int suff;
    int max_seg;

    Node(int l = 0) : len(l), pref(0), suff(0), max_seg(0) {}
};

Node merge(const Node& a, const Node& b) {
    if (a.len == 0) return b;
    if (b.len == 0) return a;

    Node res(a.len + b.len);
    res.pref = (a.pref == a.len) ? a.len + b.pref : a.pref;
    res.suff = (b.suff == b.len) ? b.len + a.suff : b.suff;
    res.max_seg = std::max({a.max_seg, b.max_seg, a.suff + b.pref});
    
    return res;
}

class SegmentTree {
private:
    int n;
    std::vector<Node> tree;
    std::vector<int> lazy;

    void apply(int v, int val) {
        lazy[v] = val;
        if (val == 1) {
            tree[v].pref = tree[v].suff = tree[v].max_seg = tree[v].len;
        } else {
            tree[v].pref = tree[v].suff = tree[v].max_seg = 0;
        }
    }

    void push(int v) {
        if (lazy[v] != -1) {
            apply(2 * v, lazy[v]);
            apply(2 * v + 1, lazy[v]);
            lazy[v] = -1;
        }
    }

    void build(int v, int tl, int tr) {
        tree[v] = Node(tr - tl + 1);
        if (tl == tr) return;
        int tm = (tl + tr) / 2;
        build(2 * v, tl, tm);
        build(2 * v + 1, tm + 1, tr);
    }

    void update(int v, int tl, int tr, int l, int r, int val) {
        if (l > r) return;
        if (l <= tl && tr <= r) {
            apply(v, val);
            return;
        }
        push(v);
        int tm = (tl + tr) / 2;
        if (l <= tm) update(2 * v, tl, tm, l, r, val);
        if (r > tm)  update(2 * v + 1, tm + 1, tr, l, r, val);
        tree[v] = merge(tree[2 * v], tree[2 * v + 1]);
    }

    Node query(int v, int tl, int tr, int l, int r) {
        if (l > r) return Node(0);
        if (l <= tl && tr <= r) {
            return tree[v];
        }
        push(v);
        int tm = (tl + tr) / 2;
        Node left_res(0), right_res(0);
        if (l <= tm) left_res = query(2 * v, tl, tm, l, r);
        if (r > tm)  right_res = query(2 * v + 1, tm + 1, tr, l, r);
        return merge(left_res, right_res);
    }

public:
    SegmentTree(int n) : n(n) {
        tree.assign(4 * n, Node(0));
        lazy.assign(4 * n, -1);
        build(1, 1, n);
    }

    void set_range(int l, int r, int val) {
        update(1, 1, n, l, r, val);
    }

    int get_max(int l, int r) {
        return query(1, 1, n, l, r).max_seg;
    }
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int n, q;
    std::cin >> n >> q;

    SegmentTree st(n);

    for (int i = 0; i < q; ++i) {
        std::string type;
        int l, r;
        std::cin >> type >> l >> r;

        if (type == "on") {
            st.set_range(l, r, 1);
        } else if (type == "off") {
            st.set_range(l, r, 0);
        } else if (type == "max") {
            std::cout << st.get_max(l, r) << "\n";
        }
    }

    return 0;
}