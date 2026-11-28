#include <cstddef>
#include <iostream>
#include <vector>

long long lower_bound(const std::vector<long long>& arr, long long x) {
    int l = 0;
    int r = arr.size();
    
    while (l < r) {
        int m = l + (r - l) / 2;
        if (arr[m] < x) {
            l = m + 1;
        } else {
            r = m;
        }
    }
    
    if (l < (arr.size()) && arr[l] >= x) {
        return l;
    }
    return -1;
}

long long upper_bound(const std::vector<long long>& arr, long long x) {
    int l = 0;
    int r = arr.size();
    
    while (l < r) {
        int m = l + (r - l) / 2;
        if (arr[m] <= x) {
            l = m + 1;
        } else {
            r = m;
        }
    }
    
    if (r < (arr.size())) {
        return r;
    }
    return -1;
}

int main(void) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long n{0}, q{0}, t{0}, lb{0}, ub{0}, len{0};
    std::cin >> n >> q;
    std::vector<long long> arr(n);
    for (size_t i = 0; i < n; ++i) {
        std::cin >> t;
        arr[i] = t;
    }
    for (size_t i = 0; i < q; ++i) {
        std::cin >> t;
        lb = lower_bound(arr, t);
        ub = upper_bound(arr, t);
                if (lb == -1) {
            len = 0;
        } else {
            long long real_ub = (ub == -1) ? n : ub;
            len = real_ub - lb;
        }
        std::cout << lb << ' ' << ub << ' ' << len << '\n';
    }
}
