// PriorityQueue.tpp - template implementation, included at the bottom of PriorityQueue.h.

#ifndef PRIORITYQUEUE_TPP
#define PRIORITYQUEUE_TPP

#include "Exceptions.h"

#include <utility>

template <typename T, typename Compare>
PriorityQueue<T, Compare>::PriorityQueue(int initialCapacity)
    : data_(nullptr), size_(0), capacity_(initialCapacity < 1 ? 1 : initialCapacity), before_() {
    data_ = new T[capacity_];
}

template <typename T, typename Compare>
PriorityQueue<T, Compare>::PriorityQueue(const PriorityQueue& other)
    : data_(nullptr), size_(other.size_), capacity_(other.capacity_), before_(other.before_) {
    data_ = new T[capacity_];
    for (int i = 0; i < size_; ++i) {
        data_[i] = other.data_[i];
    }
}

template <typename T, typename Compare>
PriorityQueue<T, Compare>& PriorityQueue<T, Compare>::operator=(const PriorityQueue& other) {
    if (this != &other) {
        T* fresh = new T[other.capacity_];
        for (int i = 0; i < other.size_; ++i) {
            fresh[i] = other.data_[i];
        }
        delete[] data_;
        data_ = fresh;
        size_ = other.size_;
        capacity_ = other.capacity_;
        before_ = other.before_;
    }
    return *this;
}

template <typename T, typename Compare>
PriorityQueue<T, Compare>::~PriorityQueue() {
    delete[] data_;
}

template <typename T, typename Compare>
void PriorityQueue<T, Compare>::grow() {
    const int newCapacity = capacity_ * 2;
    T* bigger = new T[newCapacity];
    for (int i = 0; i < size_; ++i) {
        bigger[i] = data_[i];
    }
    delete[] data_;
    data_ = bigger;
    capacity_ = newCapacity;
}

template <typename T, typename Compare>
void PriorityQueue<T, Compare>::push(const T& value) {
    if (size_ == capacity_) {
        grow();                         // amortised O(1)
    }
    data_[size_] = value;
    siftUp(size_);
    ++size_;
}

template <typename T, typename Compare>
T PriorityQueue<T, Compare>::pop() {
    if (size_ == 0) {
        throw EmptyStructureException("priority queue");
    }
    T result = data_[0];
    data_[0] = data_[size_ - 1];        // move last leaf to the root
    --size_;
    if (size_ > 0) {
        siftDown(0);
    }
    return result;
}

template <typename T, typename Compare>
const T& PriorityQueue<T, Compare>::top() const {
    if (size_ == 0) {
        throw EmptyStructureException("priority queue");
    }
    return data_[0];
}

template <typename T, typename Compare>
void PriorityQueue<T, Compare>::siftUp(int index) {
    // Swap with parent while the child should leave before the parent.
    while (index > 0) {
        const int parent = (index - 1) / 2;
        if (before_(data_[index], data_[parent])) {
            std::swap(data_[index], data_[parent]);
            index = parent;
        } else {
            break;
        }
    }
}

template <typename T, typename Compare>
void PriorityQueue<T, Compare>::siftDown(int index) {
    // Swap with the higher-priority child until the heap property holds.
    while (true) {
        const int left = 2 * index + 1;
        const int right = left + 1;
        int best = index;
        if (left < size_ && before_(data_[left], data_[best])) {
            best = left;
        }
        if (right < size_ && before_(data_[right], data_[best])) {
            best = right;
        }
        if (best == index) {
            break;
        }
        std::swap(data_[index], data_[best]);
        index = best;
    }
}

template <typename T, typename Compare>
void PriorityQueue<T, Compare>::buildHeap() {
    // Floyd's bottom-up heapify: O(n).
    for (int i = size_ / 2 - 1; i >= 0; --i) {
        siftDown(i);
    }
}

template <typename T, typename Compare>
template <typename Pred>
int PriorityQueue<T, Compare>::removeIf(Pred pred) {
    int write = 0;
    for (int read = 0; read < size_; ++read) {
        if (!pred(data_[read])) {
            data_[write++] = data_[read];
        }
    }
    const int removed = size_ - write;
    size_ = write;
    if (removed > 0) {
        buildHeap();
    }
    return removed;
}

template <typename T, typename Compare>
template <typename Func>
void PriorityQueue<T, Compare>::traverse(Func visit) const {
    for (int i = 0; i < size_; ++i) {
        visit(data_[i]);
    }
}

template <typename T, typename Compare>
std::vector<T> PriorityQueue<T, Compare>::toSortedVector() const {
    PriorityQueue copy(*this);          // copy constructor: real queue untouched
    std::vector<T> out;
    out.reserve(static_cast<std::size_t>(size_));
    while (!copy.isEmpty()) {
        out.push_back(copy.pop());
    }
    return out;
}

template <typename T, typename Compare>
int PriorityQueue<T, Compare>::size() const { return size_; }

template <typename T, typename Compare>
bool PriorityQueue<T, Compare>::isEmpty() const { return size_ == 0; }

template <typename T, typename Compare>
void PriorityQueue<T, Compare>::clear() { size_ = 0; }

#endif // PRIORITYQUEUE_TPP
