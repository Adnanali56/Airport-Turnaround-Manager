// SortUtils.tpp - merge sort implementation.

#ifndef SORTUTILS_TPP
#define SORTUTILS_TPP

#include <cstddef>

namespace sortdetail {

template <typename T, typename Compare>
void mergeRange(std::vector<T>& items, std::vector<T>& buffer,
                std::size_t left, std::size_t mid, std::size_t right, Compare lessThan) {
    std::size_t i = left;
    std::size_t j = mid;
    std::size_t k = left;
    while (i < mid && j < right) {
        // "<=" behaviour (take from left unless right is strictly smaller) = stable.
        if (lessThan(items[j], items[i])) {
            buffer[k++] = items[j++];
        } else {
            buffer[k++] = items[i++];
        }
    }
    while (i < mid) {
        buffer[k++] = items[i++];
    }
    while (j < right) {
        buffer[k++] = items[j++];
    }
    for (std::size_t m = left; m < right; ++m) {
        items[m] = buffer[m];
    }
}

template <typename T, typename Compare>
void mergeSortRange(std::vector<T>& items, std::vector<T>& buffer,
                    std::size_t left, std::size_t right, Compare lessThan) {
    if (right - left < 2) {
        return;                                   // 0 or 1 element: already sorted
    }
    const std::size_t mid = left + (right - left) / 2;
    mergeSortRange(items, buffer, left, mid, lessThan);
    mergeSortRange(items, buffer, mid, right, lessThan);
    mergeRange(items, buffer, left, mid, right, lessThan);
}

} // namespace sortdetail

template <typename T, typename Compare>
void mergeSort(std::vector<T>& items, Compare lessThan) {
    if (items.size() < 2) {
        return;
    }
    std::vector<T> buffer(items.size());
    sortdetail::mergeSortRange(items, buffer, 0, items.size(), lessThan);
}

#endif // SORTUTILS_TPP
