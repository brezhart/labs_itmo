#include "sort.h"
#include <gtest/gtest.h>
#include <algorithm>
#include <functional>
#include <memory>
#include <numeric>
#include <random>
#include <vector>

TEST(QuickSort, EmptyAndSingle) {
    quicksort::sort(static_cast<int *>(nullptr), static_cast<int *>(nullptr), std::less<int>{});
    int x = 7;
    quicksort::sort(&x, &x + 1, std::less<int>{});
    EXPECT_EQ(x, 7);
}

TEST(QuickSort, RandomSubrangesAndDuplicates) {
    std::mt19937 rnd(42);
    for (int n = 0; n <= 256; ++n) {
        std::vector<int> a(n + 2);
        for (auto &x : a) {
            x = int(rnd() % 21) - 10;
        }
        auto expected = a;
        std::sort(expected.begin() + 1, expected.end() - 1, std::greater<int>{});
        quicksort::sort(a.data() + 1, a.data() + n + 1, std::greater<int>{});
        ASSERT_EQ(a, expected) << n;
    }
}

TEST(QuickSort, OrderedReversedAndEqual) {
    std::vector<int> a(10000);
    std::iota(a.begin(), a.end(), 0);
    const auto expected = a;
    quicksort::sort(a.data(), a.data() + a.size(), std::less<int>{});
    EXPECT_EQ(a, expected);
    std::reverse(a.begin(), a.end());
    quicksort::sort(a.data(), a.data() + a.size(), std::less<int>{});
    EXPECT_EQ(a, expected);
    std::fill(a.begin(), a.end(), 5);
    quicksort::sort(a.data(), a.data() + a.size(), std::less<int>{});
    EXPECT_EQ(a, std::vector<int>(a.size(), 5));
}

TEST(QuickSort, MoveOnlyElements) {
    std::vector<std::unique_ptr<int>> a;
    for (int i = 99; i >= 0; --i) {
        a.push_back(std::make_unique<int>(i));
    }
    quicksort::sort(a.data(), a.data() + a.size(), [](const auto &x, const auto &y) { return *x < *y; });
    for (int i = 0; i < 100; ++i) {
        ASSERT_TRUE(a[i]);
        EXPECT_EQ(*a[i], i);
    }
}
