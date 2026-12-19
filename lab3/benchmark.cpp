#include "sort.h"
#include <algorithm>
#include <chrono>
#include <functional>
#include <iostream>
#include <random>
#include <vector>

template<int Threshold>
bool benchmark(const std::vector<int> &input) {
    std::less<int> comp;
    std::vector<long long> times;
    for (int run = 0; run < 7; ++run) {
        auto a = input;
        auto start = std::chrono::steady_clock::now();
        quicksort::sort<Threshold>(a.data(), a.data() + a.size(), comp);
        auto elapsed = std::chrono::steady_clock::now() - start;
        if (!std::is_sorted(a.begin(), a.end())) {
            return false;
        }
        times.push_back(std::chrono::duration_cast<std::chrono::microseconds>(elapsed).count());
    }
    std::sort(times.begin(), times.end());
    std::cout << Threshold << ": " << times[3] << " us\n";
    return true;
}

template<int... Thresholds>
bool benchmark_all(const std::vector<int> &input) {
    return (benchmark<Thresholds>(input) && ...);
}

int main() {
    std::mt19937 rnd(42);
    std::vector<int> input(200000);
    for (int &value : input) {
        value = int(rnd() % 1000000);
    }
    return benchmark_all<4, 8, 16, 24, 32, 48, 64, 80, 96, 128>(input) ? 0 : 1;
}
