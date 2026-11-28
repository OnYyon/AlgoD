#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;

    std::vector<double> numbers(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> numbers[i];
    }

    if (n < 2) {
        std::cout << 0.0 << '\n';
        return 0;
    }

    double min_val = numbers[0];
    double max_val = numbers[0];
    for (double x : numbers) {
        if (x < min_val) min_val = x;
        if (x > max_val) max_val = x;
    }

    if (min_val == max_val) {
        std::cout << 0.0 << '\n';
        return 0;
    }

    int bucket_count = n;
    double bucket_width = (max_val - min_val) / bucket_count;
    std::vector<double> bucket_min(bucket_count, 0.0);
    std::vector<double> bucket_max(bucket_count, 0.0);
    std::vector<bool>   bucket_used(bucket_count, false);

    for (double x : numbers) {
        int idx = (x - min_val) / bucket_width; 
        if (idx >= bucket_count) idx = bucket_count - 1;
        if (!bucket_used[idx]) {
            bucket_used[idx] = true;
            bucket_min[idx] = x;
            bucket_max[idx] = x;
        } else {
            if (x < bucket_min[idx]) bucket_min[idx] = x;
            if (x > bucket_max[idx]) bucket_max[idx] = x;
        }
    }

    double max_gap = 0.0;
    double prev_max = min_val;
    for (int i = 0; i < bucket_count; ++i) {
        if (!bucket_used[i]) continue;
        double gap = bucket_min[i] - prev_max;
        if (gap > max_gap) {
            max_gap = gap;
        }
        prev_max = bucket_max[i];
    }

    std::cout << max_gap << '\n';
    return 0;
}