#include "array.h"
#include <iostream>

int main() {
    Array<int> numbers;
    for (int i = 1; i <= 10; ++i) {
        numbers.insert(i);
    }
    for (auto it = numbers.iterator(); it.hasNext(); it.next()) {
        it.set(it.get() * 2);
    }
    for (auto it = numbers.iterator(); it.hasNext(); it.next()) {
        std::cout << it.get() << '\n';
    }
}
