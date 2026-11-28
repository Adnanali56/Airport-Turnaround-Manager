// LinkedList.h
// Custom singly linked list template (course-level data structure) that can
// also run as a CIRCULAR linked list (tail->next points back to head).
//
// Used for:
//   * Airport service events (kept sorted by start time with insertSorted)
//   * Airport crew tasks and gates
//   * Each bucket of HashTable<K, V>  (separate chaining)
//   * Airport gate rotation - a circular list of gate ids used round-robin
//
// Owns its nodes, so it follows the Rule of Three:
// destructor, copy constructor and copy-assignment all perform deep copies
// (a copy of a circular list is also circular).
//
// HOW CIRCULAR MODE STAYS SAFE
//   * Read-only loops (traverse, findFirst, toVector...) visit exactly size_
//     nodes, so they stop even though the last node points back to head.
//   * Every function that changes links creates a CircleGuard first. The guard
//     temporarily sets tail_->next = nullptr ("open the circle"), the normal
//     linear code runs, and the guard's destructor closes the circle again
//     (tail_->next = head_), even if an exception is thrown. This is RAII.
//
// Complexity summary (n = size):
//   pushFront / pushBack ........ O(1)   (tail pointer kept)
//   insertSorted ................ O(n)
//   findFirst / removeFirst ..... O(n)
//   traverse .................... O(n)
//   hasCycle (Floyd) ............ O(n) time, O(1) space
//   isCircular .................. O(n)
//   makeCircular / disconnect ... O(1)
//   reverse ..................... O(n)
//   rotate(k) ................... O(k mod n)

#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <vector>

template <typename T>
class LinkedList {
public:
    LinkedList();
    LinkedList(const LinkedList& other);              // deep copy
    LinkedList& operator=(const LinkedList& other);   // deep copy
    ~LinkedList();

    void pushFront(const T& value);
    void pushBack(const T& value);
    LinkedList& operator+=(const T& value);           // same as pushBack

    // Insert before the first element e where lessThan(value, e) is true,
    // so the list stays ordered. Equal elements keep insertion order.
    template <typename Compare>
    void insertSorted(const T& value, Compare lessThan);

    // Return a pointer to the first element matching pred, or nullptr.
    template <typename Pred>
    T* findFirst(Pred pred);
    template <typename Pred>
    const T* findFirst(Pred pred) const;

    // Remove the first / every element matching pred.
    template <typename Pred>
    bool removeFirst(Pred pred);
    template <typename Pred>
    int removeAll(Pred pred);

    // Visit every element once, starting at head (read-only / mutable).
    template <typename Func>
    void traverse(Func visit) const;
    template <typename Func>
    void modifyEach(Func visit);

    const T& front() const;      // throws EmptyStructureException
    const T& back() const;       // throws EmptyStructureException
    T popFront();                // throws EmptyStructureException

    int size() const;
    bool isEmpty() const;
    void clear();                // safe for linear AND circular lists
    std::vector<T> toVector() const;

    // ---------------- Circular linked list operations ----------------
    // Floyd's tortoise-and-hare: follows the real next pointers.
    // true if any node is reached twice (the list loops), false if a
    // nullptr is reached. Never uses size_, so it really tests the links.
    bool hasCycle() const;

    // true if the list is non-empty and following next from head comes
    // back to head (i.e. tail->next == head). An empty list is not circular.
    bool isCircular() const;

    // Link tail->next to head. Throws EmptyStructureException if empty.
    void makeCircular();

    // Break the loop: tail->next = nullptr. The elements stay in the list.
    void disconnectCircular();

    // Reverse the order of the elements. Works in linear and circular mode;
    // a circular list stays circular.
    void reverse();

    // Move the head k steps forward (k < 0 moves backward). Example:
    // [A B C D] rotate(1) -> [B C D A]. Works in both modes. No-op if size < 2.
    void rotate(int k);

private:
    struct Node {
        T data;
        Node* next;
        Node(const T& value, Node* nextNode) : data(value), next(nextNode) {}
    };

    // RAII helper: opens the circle on construction, closes it on destruction.
    class CircleGuard {
    public:
        explicit CircleGuard(LinkedList& list) : list_(list) { list_.openCircle(); }
        ~CircleGuard() { list_.closeCircle(); }
        CircleGuard(const CircleGuard&) = delete;
        CircleGuard& operator=(const CircleGuard&) = delete;
    private:
        LinkedList& list_;
    };

    Node* head_;
    Node* tail_;
    int size_;
    bool circular_;              // true while the list is kept circular

    void copyFrom(const LinkedList& other);
    void openCircle();           // tail_->next = nullptr (if tail exists)
    void closeCircle();          // tail_->next = head_ when circular_, else nullptr
};

#include "LinkedList.tpp"

#endif // LINKEDLIST_H
