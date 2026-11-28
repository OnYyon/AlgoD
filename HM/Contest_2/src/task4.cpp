#include <iostream>
#include <limits>
#include <vector>
#include <string>
#include <algorithm>


class SegmentTreeMin {
private:
    int n;
    std::vector<long long> tree;

    void pull(int v) {
        tree[v] = std::min(tree[2 * v], tree[2 * v + 1]);
    }

public:
    SegmentTreeMin(const std::vector<long long>& a) {
        int size = a.size();
        n = 1;
        while (n < size) n <<= 1;
        tree.assign(2 * n, std::numeric_limits<long long>::max());

        for (int i = 0; i < size; ++i) {
            tree[n + i] = a[i];
        }

        for (int v = n - 1; v >= 1; --v) {
            pull(v);
        }
    }

    void update(int idx, long long val) {
        int v = n + idx;
        tree[v] = val;
        v >>= 1;
        while (v >= 1) {
            pull(v);
            v >>= 1;
        }
    }

    long long query(int l, int r) {
        long long res = std::numeric_limits<long long>::max();
        l += n;
        r += n;
        while (l < r) {
            if (l & 1) {
                res = std::min(res, tree[l]);
                l++;
            }
            if (r & 1) {
                r--;
                res = std::min(res, tree[r]);
            }
            l >>= 1;
            r >>= 1;
        }
        return res;
    }
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int n, q;
    std::cin >> n >> q;

    std::vector<long long> a(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> a[i];
    }

    SegmentTreeMin st(a);
    for (int it = 0; it < q; ++it) {
        std::string type;
        std::cin >> type;

        if (type == "set") {
            int d;
            long long v;
            std::cin >> d >> v;
            st.update(d - 1, v);
        } else if (type == "min") {
            int l, r;
            std::cin >> l >> r;
            std::cout << st.query(l - 1, r) << "\n";
        }
    }

    return 0;
}
