#include "array.h"
#include <gtest/gtest.h>
#include <string>

TEST(ArrayTest, InsertRemoveAndGrow) {
    Array<std::string> a(0);
    EXPECT_FALSE(a.iterator().hasNext());
    EXPECT_FALSE(a.reverseIterator().hasNext());
    EXPECT_EQ(a.insert("a"), 0);
    a.insert("b");
    EXPECT_EQ(a.insert(1, "a"), 1);
    a.insert(0, "b");
    EXPECT_EQ(a[0], "b");
    EXPECT_EQ(a[1], "a");
    a.remove(1);
    a.remove(2);
    EXPECT_EQ(a.size(), 2);
    EXPECT_EQ(a[1], "a");
}

TEST(ArrayTest, CopyAndMove) {
    Array<std::string> a;
    a.insert("original");
    auto b = a;
    b[0] = "copy";
    EXPECT_EQ(a[0], "original");
    Array<std::string> c;
    c = b;
    b.remove(0);
    auto d = std::move(c);
    EXPECT_EQ(c.size(), 0);
    c.insert("reused");
    b = std::move(d);
    EXPECT_EQ(b[0], "copy");
    EXPECT_EQ(c[0], "reused");
}

TEST(ArrayTest, BothDirections) {
    Array<int> a;
    for (int i = 1; i <= 10; ++i) {
        a.insert(i);
    }
    for (auto it = a.iterator(); it.hasNext(); it.next()) {
        it.set(it.get() * 2);
    }
    const auto &view = a;
    int expected = 20;
    for (auto it = view.reverseIterator(); it.hasNext(); it.next()) {
        EXPECT_EQ(it.get(), expected);
        expected -= 2;
    }
    EXPECT_EQ(expected, 0);
}
