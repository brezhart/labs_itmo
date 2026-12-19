#include "sort.h"
#include <iostream>

int main() {
    int a[] = {7, -2, 4, 7, 0, 3};
    quicksort::sort<1>(a, a + 6, [](int x, int y) { return x < y; });
    for (int x : a) {
        std::cout << x << ' ';
    }
    std::cout << '\n';
}
