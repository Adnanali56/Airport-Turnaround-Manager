// linkedlist.tpp - LinkedList<T> function bodies (included at the bottom of linkedlist.h)

template <typename T>
LinkedList<T>::LinkedList() : head_(nullptr), tail_(nullptr), size_(0), circular_(false) {}

template <typename T>
LinkedList<T>::LinkedList(const LinkedList& other) : LinkedList() {
    copyFrom(other);
}

template <typename T>
LinkedList<T>& LinkedList<T>::operator=(const LinkedList& other) {
    if (this != &other) {
        clear();
        copyFrom(other);
    }
    return *this;
}

template <typename T>
LinkedList<T>::~LinkedList() {
    clear();
}

// ---------------- basic operations ----------------

template <typename T>
void LinkedList<T>::pushFront(const T& value) {
    Node* node = new Node(value, head_);
    head_ = node;
    if (tail_ == nullptr) {
        tail_ = node;
    }
    ++size_;
    fixRing();
}

template <typename T>
void LinkedList<T>::pushBack(const T& value) {
    Node* node = new Node(value, nullptr);
    if (tail_ == nullptr) {
        head_ = node;
    } else {
        tail_->next = node;
    }
    tail_ = node;
    ++size_;
    fixRing();
}

// Equal values go AFTER the existing ones (stable order).
template <typename T>
void LinkedList<T>::insertSorted(const T& value) {
    if (head_ == nullptr || value < head_->data) {
        pushFront(value);
        return;
    }
    Node* current = head_;
    while (current != tail_ && !(value < current->next->data)) {
        current = current->next;
    }
    Node* node = new Node(value, current->next);
    current->next = node;
    if (current == tail_) {
        tail_ = node;
    }
    ++size_;
    fixRing();
}

template <typename T>
T LinkedList<T>::popFront() {
    if (head_ == nullptr) {
        throw AirportError("The list is empty");
    }
    Node* oldHead = head_;
    const T value = oldHead->data;
    if (size_ == 1) {
        head_ = nullptr;
        tail_ = nullptr;
    } else {
        head_ = oldHead->next;
    }
    delete oldHead;
    --size_;
    fixRing();
    return value;
}

template <typename T>
const T& LinkedList<T>::front() const {
    if (head_ == nullptr) {
        throw AirportError("The list is empty");
    }
    return head_->data;
}

// Count steps (not "until nullptr") so it is safe on a circular list.
template <typename T>
template <typename Test>
T* LinkedList<T>::findIf(Test test) {
    Node* current = head_;
    for (int i = 0; i < size_; ++i) {
        if (test(current->data)) {
            return &current->data;
        }
        current = current->next;
    }
    return nullptr;
}

template <typename T>
template <typename Test>
const T* LinkedList<T>::findIf(Test test) const {
    const Node* current = head_;
    for (int i = 0; i < size_; ++i) {
        if (test(current->data)) {
            return &current->data;
        }
        current = current->next;
    }
    return nullptr;
}

template <typename T>
template <typename Test>
int LinkedList<T>::removeIf(Test test) {
    if (tail_ != nullptr) {
        tail_->next = nullptr;              // open the ring while we change links
    }
    int removed = 0;
    Node* previous = nullptr;
    Node* current = head_;
    while (current != nullptr) {
        Node* next = current->next;
        if (test(current->data)) {
            if (previous == nullptr) {
                head_ = next;
            } else {
                previous->next = next;
            }
            if (current == tail_) {
                tail_ = previous;
            }
            delete current;
            --size_;
            ++removed;
        } else {
            previous = current;
        }
        current = next;
    }
    fixRing();                              // close the ring again if needed
    return removed;
}

template <typename T>
template <typename Action>
void LinkedList<T>::forEach(Action action) const {
    const Node* current = head_;
    for (int i = 0; i < size_; ++i) {
        action(current->data);
        current = current->next;
    }
}

template <typename T>
int LinkedList<T>::size() const {
    return size_;
}

template <typename T>
bool LinkedList<T>::isEmpty() const {
    return size_ == 0;
}

// ---------------- circular list operations ----------------

// Floyd's tortoise and hare. Follows the REAL pointers.
// slow moves 1 step, fast moves 2. If they meet there is a cycle.
// If fast reaches nullptr the list has an end, so no cycle.
template <typename T>
bool LinkedList<T>::hasCycle() const {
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

// Walk size_ steps from head. Back at head -> circular.
template <typename T>
bool LinkedList<T>::isCircular() const {
    if (head_ == nullptr) {
        return false;
    }
    const Node* current = head_;
    for (int i = 0; i < size_; ++i) {
        if (current == nullptr) {
            return false;
        }
        current = current->next;
    }
    return current == head_;
}

template <typename T>
void LinkedList<T>::makeCircular() {
    if (head_ == nullptr) {
        throw AirportError("Cannot make an empty list circular");
    }
    circular_ = true;
    fixRing();                              // tail->next = head
}

template <typename T>
void LinkedList<T>::disconnectCircular() {
    circular_ = false;
    fixRing();                              // tail->next = nullptr
}

template <typename T>
void LinkedList<T>::reverse() {
    if (size_ < 2) {
        return;
    }
    tail_->next = nullptr;                  // work on a straight list
    Node* previous = nullptr;
    Node* current = head_;
    while (current != nullptr) {
        Node* next = current->next;
        current->next = previous;           // flip the arrow
        previous = current;
        current = next;
    }
    tail_ = head_;
    head_ = previous;
    fixRing();
}

// Moves the first k items to the back. rotate(1): A B C -> B C A
template <typename T>
void LinkedList<T>::rotate(int k) {
    if (size_ < 2) {
        return;
    }
    k = k % size_;
    if (k < 0) {
        k += size_;
    }
    for (int i = 0; i < k; ++i) {
        Node* first = head_;
        head_ = first->next;
        first->next = nullptr;
        tail_->next = first;
        tail_ = first;
    }
    fixRing();
}

// The ring is opened FIRST, otherwise the delete loop would never end.
template <typename T>
void LinkedList<T>::clear() {
    if (tail_ != nullptr) {
        tail_->next = nullptr;
    }
    while (head_ != nullptr) {
        Node* next = head_->next;
        delete head_;
        head_ = next;
    }
    tail_ = nullptr;
    size_ = 0;
    circular_ = false;
}

// ---------------- private helpers ----------------

// After any change: circular -> tail points to head, linear -> tail points to nullptr
template <typename T>
void LinkedList<T>::fixRing() {
    if (tail_ != nullptr) {
        tail_->next = circular_ ? head_ : nullptr;
    }
}

template <typename T>
void LinkedList<T>::copyFrom(const LinkedList& other) {
    const Node* current = other.head_;
    for (int i = 0; i < other.size_; ++i) {
        pushBack(current->data);
        current = current->next;
    }
    if (other.circular_) {
        makeCircular();
    }
}
