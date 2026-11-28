#include <iostream>
#include <vector>

long long merge(std::vector<int>& a, std::vector<int>& buf, int l, int m, int r) {
    long long cnt = 0;
    int i = l, j = m + 1, k = l;

    while (i <= m && j <= r) {
        if (a[i] <= a[j]) {
            buf[k++] = a[i++];
        } else {
            cnt += (m - i + 1);
            buf[k++] = a[j++];
        }
    }

    while (i <= m) buf[k++] = a[i++];
    while (j <= r) buf[k++] = a[j++];

    for (int p = l; p <= r; ++p) a[p] = buf[p];

    return cnt;
}

long long merge_sort(std::vector<int>& a, std::vector<int>& buf, int l, int r) {
    if (l >= r) return 0;

    int m = l + (r - l) / 2;
    long long cnt = 0;

    cnt += merge_sort(a, buf, l, m);
    cnt += merge_sort(a, buf, m + 1, r);
    cnt += merge(a, buf, l, m, r);

    return cnt;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int i = 0; i < n; ++i) std::cin >> a[i];
    std::vector<int> buf(n);
    std::cout << merge_sort(a, buf, 0, n - 1) << "\n";
    return 0;
}