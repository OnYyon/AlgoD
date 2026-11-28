#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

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
    }

    void update(int idx, int val) {
        int v = n + idx;
        tree[v] += val;
        v >>= 1;
        while (v >= 1) {
            pull(v);
            v >>= 1;
        }
    }

    int query(int l, int r) {
        int res = 0;
        l += n;
        r += n;
        while (l < r) {
            if (l & 1) {
                res += tree[l];
                l++;
            }
            if (r & 1) {
                r--;
                res += tree[r];
            }
            l >>= 1;
            r >>= 1;
        }
        return res;
    }
};

struct Query {
    std::string type;
    int t;
    int T;
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int q;
    if (!(std::cin >> q)) return 0;

    std::vector<Query> queries(q);
    std::vector<int> coords;
    coords.reserve(2 * q);

    for (int i = 0; i < q; ++i) {
        std::cin >> queries[i].type >> queries[i].t;
        coords.push_back(queries[i].t);
        if (queries[i].type == "count") {
            std::cin >> queries[i].T;
            coords.push_back(queries[i].t - queries[i].T + 1);
        }
    }

    std::sort(coords.begin(), coords.end());
    coords.erase(std::unique(coords.begin(), coords.end()), coords.end());

    SegmentTree st(coords.size());

    for (int i = 0; i < q; ++i) {
        if (queries[i].type == "event") {
            int idx = std::lower_bound(coords.begin(), coords.end(), queries[i].t) - coords.begin();
            st.update(idx, 1);
        } else {
            int left_val = queries[i].t - queries[i].T + 1;
            int right_val = queries[i].t;

            int l = std::lower_bound(coords.begin(), coords.end(), left_val) - coords.begin();
            int r = std::upper_bound(coords.begin(), coords.end(), right_val) - coords.begin();

            std::cout << st.query(l, r) << "\n";
        }
    }

    return 0;
}