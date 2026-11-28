#include <iomanip>
#include <cstring>
#include <iostream>
#include <vector>

std::uint64_t convert_uint(double f) {
    f += 0.0;
    std::uint64_t t;
    std::memcpy(&t, &f, sizeof(t));
    return t;
}

double from_bits(std::uint64_t u) {
    double d;
    std::memcpy(&d, &u, sizeof d);
    return d;
}

void radix_sort_u64(std::vector<std::uint64_t>& v) {
    constexpr std::size_t BITS   = 11;
    constexpr std::size_t RADIX  = std::size_t{1} << BITS;
    constexpr std::size_t MASK   = RADIX - 1;
    constexpr std::size_t PASSES = 6;
    std::vector<std::uint64_t> tmp(v.size());

    for (std::size_t pass = 0; pass < PASSES; ++pass) {
        std::size_t shift = pass * BITS;
        std::vector<std::size_t> count(RADIX, 0);
        for (size_t i = 0; i < v.size(); i++) {
            ++count[(v[i] >> shift) & MASK];
        }
        std::size_t total = 0;
        for (std::size_t i = 0; i < RADIX; ++i) {
            std::size_t c = count[i];
            count[i] = total;
            total += c;
        }

        for (size_t i = 0; i < v.size(); i++) {
            tmp[count[(v[i] >> shift) & MASK]++] = v[i];
        }
        v.swap(tmp);
    }
}

int main() {
    int n{0};
    std::cin >> n;
    std::vector<std::uint64_t> arr(n);
    for (int i = 0; i < n; ++i) {
        double a;
        std::cin >> a;
        arr[i] = convert_uint(a);
    }
    radix_sort_u64(arr);
    double mx = 0.0;
    double prev = from_bits(arr[0]);
    for (std::size_t i = 1; i < arr.size(); ++i) {
        double cur = from_bits(arr[i]);
        if (cur - prev > mx) mx = cur - prev;
        prev = cur;
    }

    std::cout << std::setprecision(12) << mx << '\n';
    return 0;
}
