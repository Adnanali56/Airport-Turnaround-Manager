// linkedlist.h - singly linked list template that can also be made circular
//   Linear:   head -> A -> B -> C -> nullptr
//   Circular: head -> A -> B -> C -> back to A   (tail->next == head)
//
//   pushFront / pushBack / popFront ...... O(1)
//   insertSorted / findIf / removeIf ..... O(n)
//   hasCycle (Floyd) ..................... O(n) time, O(1) memory
//   isCircular / reverse / clear ......... O(n)
//   makeCircular / disconnectCircular .... O(1)
//   rotate(k) ............................ O(k mod n)
#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "common.h"

template <typename T>
class LinkedList {
public:
    LinkedList();
    LinkedList(const LinkedList& other);                // Rule of Three
    LinkedList& operator=(const LinkedList& other);
    ~LinkedList();

    // basic operations
    void pushFront(const T& value);
    void pushBack(const T& value);
    void insertSorted(const T& value);                  // keeps order using T's operator<
    T popFront();
    const T& front() const;

    template <typename Test>
    T* findIf(Test test);                               // first item where test(item) is true

    template <typename Test>
    const T* findIf(Test test) const;

    template <typename Test>
    int removeIf(Test test);                            // removes all matches, returns count

    template <typename Action>
    void forEach(Action action) const;                  // action(item) for each item

    int size() const;
    bool isEmpty() const;

    // circular list operations
    bool hasCycle() const;
    bool isCircular() const;
    void makeCircular();
    void disconnectCircular();
    void reverse();
    void rotate(int k);
    void clear();

private:
    struct Node {
        T data;
        Node* next;
        Node(const T& value, Node* nextNode) : data(value), next(nextNode) {}
    };

    Node* head_;
    Node* tail_;
    int size_;
    bool circular_;         // true -> keep tail_->next pointing at head_

    void fixRing();
    void copyFrom(const LinkedList& other);
};

#include "linkedlist.tpp"

#endif
