// LinkedList.tpp - template implementation, included at the bottom of LinkedList.h.

#ifndef LINKEDLIST_TPP
#define LINKEDLIST_TPP

#include "Exceptions.h"

// ======================================================================
// Construction / Rule of Three
// ======================================================================

template <typename T>
LinkedList<T>::LinkedList() : head_(nullptr), tail_(nullptr), size_(0), circular_(false) {}

template <typename T>
LinkedList<T>::LinkedList(const LinkedList& other)
    : head_(nullptr), tail_(nullptr), size_(0), circular_(false) {
    copyFrom(other);
}

template <typename T>
LinkedList<T>& LinkedList<T>::operator=(const LinkedList& other) {
    if (this != &other) {      // guard against self-assignment
        clear();
        copyFrom(other);
    }
    return *this;
}

template <typename T>
LinkedList<T>::~LinkedList() {
    clear();                   // clear() handles circular lists
}

template <typename T>
void LinkedList<T>::copyFrom(const LinkedList& other) {
    // Allocate a brand-new node for every element: deep copy.
    // Count-based loop: also stops correctly when other is circular.
    const Node* cur = other.head_;
    for (int i = 0; i < other.size_; ++i, cur = cur->next) {
        pushBack(cur->data);
    }
    if (other.circular_ && size_ > 0) {
        makeCircular();        // the copy keeps the same shape
    }
}

// ======================================================================
// Circle helpers
// ======================================================================

template <typename T>
void LinkedList<T>::openCircle() {
    if (tail_ != nullptr) {
        tail_->next = nullptr;
    }
}

template <typename T>
void LinkedList<T>::closeCircle() {
    if (tail_ != nullptr) {
        tail_->next = (circular_ ? head_ : nullptr);
    }
}

// ======================================================================
// Insertion
// ======================================================================

template <typename T>
void LinkedList<T>::pushFront(const T& value) {
    CircleGuard guard(*this);
    head_ = new Node(value, head_);
    if (tail_ == nullptr) {
        tail_ = head_;
    }
    ++size_;
}

template <typename T>
void LinkedList<T>::pushBack(const T& value) {
    CircleGuard guard(*this);
    Node* node = new Node(value, nullptr);
    if (tail_ == nullptr) {
        head_ = tail_ = node;
    } else {
        tail_->next = node;
        tail_ = node;
    }
    ++size_;
}

template <typename T>
LinkedList<T>& LinkedList<T>::operator+=(const T& value) {
    pushBack(value);
    return *this;
}

template <typename T>
template <typename Compare>
void LinkedList<T>::insertSorted(const T& value, Compare lessThan) {
    CircleGuard guard(*this);
    // Case 1: empty list or new value goes before the head.
    if (head_ == nullptr || lessThan(value, head_->data)) {
        head_ = new Node(value, head_);
        if (tail_ == nullptr) {
            tail_ = head_;
        }
        ++size_;
        return;
    }
    // Case 2: walk until the next node is "greater" than value.
    Node* cur = head_;
    while (cur->next != nullptr && !lessThan(value, cur->next->data)) {
        cur = cur->next;
    }
    cur->next = new Node(value, cur->next);
    if (cur == tail_) {
        tail_ = cur->next;
    }
    ++size_;
}

// ======================================================================
// Search
// ======================================================================

template <typename T>
template <typename Pred>
T* LinkedList<T>::findFirst(Pred pred) {
    Node* cur = head_;
    for (int i = 0; i < size_; ++i, cur = cur->next) {
        if (pred(cur->data)) {
            return &cur->data;
        }
    }
    return nullptr;
}

template <typename T>
template <typename Pred>
const T* LinkedList<T>::findFirst(Pred pred) const {
    const Node* cur = head_;
    for (int i = 0; i < size_; ++i, cur = cur->next) {
        if (pred(cur->data)) {
            return &cur->data;
        }
    }
    return nullptr;
}

// ======================================================================
// Removal
// ======================================================================

template <typename T>
template <typename Pred>
bool LinkedList<T>::removeFirst(Pred pred) {
    CircleGuard guard(*this);
    Node* prev = nullptr;
    for (Node* cur = head_; cur != nullptr; prev = cur, cur = cur->next) {
        if (pred(cur->data)) {
            // Unlink cur, fixing head_ and tail_ when needed.
            if (prev == nullptr) {
                head_ = cur->next;
            } else {
                prev->next = cur->next;
            }
            if (cur == tail_) {
                tail_ = prev;
            }
            delete cur;
            --size_;
            if (size_ == 0) {
                circular_ = false;     // an empty list is not circular
            }
            return true;
        }
    }
    return false;
}

template <typename T>
template <typename Pred>
int LinkedList<T>::removeAll(Pred pred) {
    CircleGuard guard(*this);
    int removed = 0;
    Node* prev = nullptr;
    Node* cur = head_;
    while (cur != nullptr) {
        Node* next = cur->next;
        if (pred(cur->data)) {
            if (prev == nullptr) {
                head_ = next;
            } else {
                prev->next = next;
            }
            if (cur == tail_) {
                tail_ = prev;
            }
            delete cur;
            --size_;
            ++removed;
        } else {
            prev = cur;
        }
        cur = next;
    }
    if (size_ == 0) {
        circular_ = false;
    }
    return removed;
}

template <typename T>
T LinkedList<T>::popFront() {
    if (head_ == nullptr) {
        throw EmptyStructureException("linked list");
    }
    CircleGuard guard(*this);
    Node* old = head_;
    T value = old->data;
    head_ = old->next;
    if (head_ == nullptr) {
        tail_ = nullptr;
        circular_ = false;
    }
    delete old;
    --size_;
    return value;
}

template <typename T>
void LinkedList<T>::clear() {
    openCircle();              // break the loop first, or the walk never ends
    Node* cur = head_;
    while (cur != nullptr) {
        Node* next = cur->next;
        delete cur;
        cur = next;
    }
    head_ = tail_ = nullptr;
    size_ = 0;
    circular_ = false;
}

// ======================================================================
// Traversal & access
// ======================================================================

template <typename T>
template <typename Func>
void LinkedList<T>::traverse(Func visit) const {
    const Node* cur = head_;
    for (int i = 0; i < size_; ++i, cur = cur->next) {
        visit(cur->data);
    }
}

template <typename T>
template <typename Func>
void LinkedList<T>::modifyEach(Func visit) {
    Node* cur = head_;
    for (int i = 0; i < size_; ++i, cur = cur->next) {
        visit(cur->data);
    }
}

template <typename T>
const T& LinkedList<T>::front() const {
    if (head_ == nullptr) {
        throw EmptyStructureException("linked list");
    }
    return head_->data;
}

template <typename T>
const T& LinkedList<T>::back() const {
    if (tail_ == nullptr) {
        throw EmptyStructureException("linked list");
    }
    return tail_->data;
}

template <typename T>
int LinkedList<T>::size() const { return size_; }

template <typename T>
bool LinkedList<T>::isEmpty() const { return size_ == 0; }

template <typename T>
std::vector<T> LinkedList<T>::toVector() const {
    std::vector<T> out;
    out.reserve(static_cast<std::size_t>(size_));
    traverse([&out](const T& value) { out.push_back(value); });
    return out;
}

// ======================================================================
// Circular linked list operations
// ======================================================================

template <typename T>
bool LinkedList<T>::hasCycle() const {
    // Floyd's cycle detection: slow moves 1 step, fast moves 2 steps.
    // If there is a loop, fast eventually laps slow and they meet.
    // If there is no loop, fast reaches nullptr.
    const Node* slow = head_;
    const Node* fast = head_;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) {
            return true;
        }
    }
    return false;
}

template <typename T>
bool LinkedList<T>::isCircular() const {
    if (head_ == nullptr) {
        return false;
    }
    // Walk at most size_ steps; a circular list arrives back at head.
    const Node* cur = head_->next;
    for (int steps = 1; steps <= size_ && cur != nullptr; ++steps) {
        if (cur == head_) {
            return true;
        }
        cur = cur->next;
    }
    return false;
}

template <typename T>
void LinkedList<T>::makeCircular() {
    if (head_ == nullptr) {
        throw EmptyStructureException("linked list (cannot make an empty list circular)");
    }
    circular_ = true;
    tail_->next = head_;
}

template <typename T>
void LinkedList<T>::disconnectCircular() {
    circular_ = false;
    openCircle();                      // tail_->next = nullptr
}

template <typename T>
void LinkedList<T>::reverse() {
    if (size_ < 2) {
        return;
    }
    CircleGuard guard(*this);          // work on a linear list
    Node* prev = nullptr;
    Node* cur = head_;
    tail_ = head_;                     // old head becomes the new tail
    while (cur != nullptr) {
        Node* next = cur->next;
        cur->next = prev;              // flip the pointer
        prev = cur;
        cur = next;
    }
    head_ = prev;                      // old tail becomes the new head
}                                      // guard re-closes the circle if needed

template <typename T>
void LinkedList<T>::rotate(int k) {
    if (size_ < 2) {
        return;
    }
    // Normalise k into 0..size_-1 (negative k rotates backwards).
    int steps = k % size_;
    if (steps < 0) {
        steps += size_;
    }
    if (steps == 0) {
        return;
    }
    // Temporarily close the ring, slide head_/tail_ forward, then restore
    // the original shape (circular or linear).
    tail_->next = head_;
    for (int i = 0; i < steps; ++i) {
        tail_ = head_;
        head_ = head_->next;
    }
    closeCircle();
}

#endif // LINKEDLIST_TPP
