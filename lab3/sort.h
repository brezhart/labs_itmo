#pragma once

#include <utility>

namespace quicksort {

template<typename T, typename Compare>
void insertion_sort(T *first, T *last, Compare &comp) {
    for (T *i = first + 1; i < last; ++i) {
        T value = std::move(*i);
        T *j = i;
        while (j > first && comp(value, j[-1])) {
            *j = std::move(j[-1]);
            --j;
        }
        *j = std::move(value);
    }
}

template<int Threshold, typename T, typename Compare>
void sort_range(T *first, T *last, Compare &comp) {
    while (last - first > Threshold) {
        T *middle = first + (last - first) / 2;
        T *pivot = last - 1;
        if (comp(*middle, *first)) {
            std::swap(*middle, *first);
        }
        if (comp(*pivot, *first)) {
            std::swap(*pivot, *first);
        }
        if (comp(*middle, *pivot)) {
            std::swap(*middle, *pivot);
        }

        T *left = first;
        T *right = pivot - 1;
        while (true) {
            while (comp(*left, *pivot)) {
                ++left;
            }
            while (right > first && comp(*pivot, *right)) {
                --right;
            }
            if (left >= right) {
                break;
            }
            std::swap(*left, *right);
            ++left;
            --right;
        }
        if (left != pivot) {
            std::swap(*left, *pivot);
        }
        if (left - first < last - (left + 1)) {
            sort_range<Threshold>(first, left, comp);
            first = left + 1;
        } else {
            sort_range<Threshold>(left + 1, last, comp);
            last = left;
        }
    }
    if (last - first > 1) {
        insertion_sort(first, last, comp);
    }
}

template<int Threshold = 16, typename T, typename Compare>
void sort(T *first, T *last, Compare comp) {
    static_assert(Threshold >= 1, "Threshold must be positive");
    if (first != last) {
        quicksort::sort_range<Threshold>(first, last, comp);
    }
}

}

using quicksort::sort;
