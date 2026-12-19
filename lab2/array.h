#pragma once

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdlib>
#include <limits>
#include <new>
#include <stdexcept>
#include <type_traits>
#include <utility>

template<typename T>
class Array final {
    T *data = nullptr;
    int count = 0;
    int capacity = 0;

    template<typename U>
    void append(U &&value) {
        new (data + count) T(std::forward<U>(value));
        ++count;
    }

    void swap(Array &other) noexcept {
        std::swap(data, other.data);
        std::swap(count, other.count);
        std::swap(capacity, other.capacity);
    }

    static void shift(T &dest, T &source) {
        if constexpr (std::is_move_assignable_v<T>) {
            dest = std::move(source);
        } else {
            dest = source;
        }
    }

public:
    Array() : Array(8) {}
    explicit Array(int capacity) : capacity(capacity) {
        static_assert(alignof(T) <= alignof(std::max_align_t));
        if (capacity < 0 || static_cast<std::size_t>(capacity) > std::numeric_limits<std::size_t>::max() / sizeof(T)) {
            throw std::bad_array_new_length();
        }
        data = static_cast<T *>(std::malloc(capacity * sizeof(T)));
        if (!data && capacity > 0) {
            throw std::bad_alloc();
        }
    }

    ~Array() {
        while (count > 0) {
            data[--count].~T();
        }
        std::free(data);
    }

    Array(const Array &other) : Array(other.capacity) {
        for (int i = 0; i < other.count; ++i) {
            append(other[i]);
        }
    }

    Array(Array &&other) noexcept {
        swap(other);
    }

    Array &operator=(Array other) {
        swap(other);
        return *this;
    }

    int size() const { return count; }
    T &operator[](int i) { return data[i]; }
    const T &operator[](int i) const { return data[i]; }

    int insert(const T &value) { return insert(count, value); }

    int insert(int index, const T &value) {
        assert(index >= 0 && index <= count);
        if (count == capacity) {
            Array next(std::max(1, capacity * 2));
            for (int i = 0; i < index; ++i) {
                next.append(std::move_if_noexcept(data[i]));
            }
            next.append(value);
            for (int i = index; i < count; ++i) {
                next.append(std::move_if_noexcept(data[i]));
            }
            swap(next);
        } else if (index == count) {
            append(value);
        } else {
            append(std::move_if_noexcept(data[count - 1]));
            for (int i = count - 2; i > index; --i) {
                shift(data[i], data[i - 1]);
            }
            data[index] = value;
        }
        return index;
    }

    void remove(int index) {
        assert(index >= 0 && index < count);
        for (int i = index; i + 1 < count; ++i) {
            shift(data[i], data[i + 1]);
        }
        data[--count].~T();
    }

    class ConstIterator {
    protected:
        const Array &array;
        int index;
        int step;
    public:
        ConstIterator(const Array &array, int index, int step)
            : array(array), index(index), step(step) {}
        bool hasNext() const { return index >= 0 && index < array.size(); }
        const T &get() const { return array[index]; }
        void next() { index += step; }
    };

    class Iterator : public ConstIterator {
        Array &owner;
    public:
        Iterator(Array &array, int index, int step)
            : ConstIterator(array, index, step), owner(array) {}
        void set(const T &value) { owner[this->index] = value; }
    };

    Iterator iterator() { return Iterator(*this, 0, 1); }
    ConstIterator iterator() const { return ConstIterator(*this, 0, 1); }
    Iterator reverseIterator() { return Iterator(*this, count - 1, -1); }
    ConstIterator reverseIterator() const { return ConstIterator(*this, count - 1, -1); }
};
