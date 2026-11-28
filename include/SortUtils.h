// SortUtils.h
// Function template: stable merge sort with a caller-supplied comparison.
// Used by the ranked turnaround report and by the benchmark.
//
// Complexity: O(n log n) time, O(n) extra space. Stable (equal items keep order).

#ifndef SORTUTILS_H
#define SORTUTILS_H

#include <vector>

template <typename T, typename Compare>
void mergeSort(std::vector<T>& items, Compare lessThan);

#include "SortUtils.tpp"

#endif // SORTUTILS_H
