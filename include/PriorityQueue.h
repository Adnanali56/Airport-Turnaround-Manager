// PriorityQueue.h
// Custom binary-heap priority queue template.
//
// Stored in a dynamic array: for index i, children are 2i+1 and 2i+2 and the
// parent is (i-1)/2. Compare(a, b) returns true when a should leave the queue
// BEFORE b. With the default std::less<T>, the smallest element comes out
// first (a min-heap).
//
// Used by Airport as PriorityQueue<DepartureSlot>: the flight with the
// earliest effective departure time (ties broken by priority score) is
// always at the top.
//
// Complexity (n = size):
//   push / pop .................. O(log n)
//   top ......................... O(1)
//   removeIf .................... O(n)  (filter + bottom-up heapify)
//   toSortedVector .............. O(n log n)

#ifndef PRIORITYQUEUE_H
#define PRIORITYQUEUE_H

#include <functional>
#include <vector>

template <typename T, typename Compare = std::less<T>>
class PriorityQueue {
public:
    explicit PriorityQueue(int initialCapacity = 16);
    PriorityQueue(const PriorityQueue& other);              // deep copy
    PriorityQueue& operator=(const PriorityQueue& other);
    ~PriorityQueue();

    void push(const T& value);
    T pop();                   // throws EmptyStructureException
    const T& top() const;      // throws EmptyStructureException

    // Remove every element matching pred, then rebuild the heap.
    // Used when a flight is delayed (remove old slot, push new slot)
    // or cancelled/deleted.
    template <typename Pred>
    int removeIf(Pred pred);

    // Visit elements in internal array (heap) order - not sorted.
    template <typename Func>
    void traverse(Func visit) const;

    // Copy the heap (copy constructor) and pop everything from the copy,
    // giving the full departure order without disturbing the real queue.
    std::vector<T> toSortedVector() const;

    int size() const;
    bool isEmpty() const;
    void clear();

private:
    T* data_;
    int size_;
    int capacity_;
    Compare before_;

    void grow();
    void siftUp(int index);
    void siftDown(int index);
    void buildHeap();
};

#include "PriorityQueue.tpp"

#endif // PRIORITYQUEUE_H
