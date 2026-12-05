// priorityqueue.h - binary MIN-heap stored in an array
//   Smallest item (by operator<) is always at index 0.
//   Children of i: 2i+1 and 2i+2.   Parent of i: (i-1)/2.
//
//   push / pop ..... O(log n)
//   top ............ O(1)
//   removeIf ....... O(n)  (remove matches, then rebuild the heap)
#ifndef PRIORITYQUEUE_H
#define PRIORITYQUEUE_H

#include "common.h"

template <typename T>
class PriorityQueue {
public:
    PriorityQueue();
    PriorityQueue(const PriorityQueue& other);          // Rule of Three
    PriorityQueue& operator=(const PriorityQueue& other);
    ~PriorityQueue();

    void push(const T& value);
    T pop();                                            // removes and returns the smallest
    const T& top() const;

    template <typename Test>
    int removeIf(Test test);

    int size() const;
    bool isEmpty() const;

private:
    T* data_;
    int capacity_;
    int size_;

    void grow();
    void siftUp(int index);
    void siftDown(int index);
};

#include "priorityqueue.tpp"

#endif
