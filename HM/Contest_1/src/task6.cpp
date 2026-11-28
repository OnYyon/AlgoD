#include <iostream>

typedef unsigned long long ull;

bool safe_power(ull mid, int k, ull a) {
    ull result = 1;
    for (int i = 0; i < k; ++i) {
        if (result > a / mid) {
            return false;
        }
        result *= mid;
    }
    return true;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    ull a;
    int k;
    if (!(std::cin >> a >> k)) return 0;
    if (a == 0) {
        std::cout << 0 << "\n";
        return 0;
    }
    if (a == 1) {
        std::cout << 1 << "\n";
        return 0;
    }
    ull left = 1;
    ull right = 1ULL << 32; 
    ull ans = 1;

    while (left <= right) {
        ull mid = left + (right - left) / 2;
        if (safe_power(mid, k, a)) {
            ans = mid;
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    std::cout << ans << "\n";
    return 0;
}
