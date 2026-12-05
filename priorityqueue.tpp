// priorityqueue.tpp - PriorityQueue<T> function bodies (included at the bottom of priorityqueue.h)

#include <utility>      // std::swap

template <typename T>
PriorityQueue<T>::PriorityQueue() : data_(new T[4]), capacity_(4), size_(0) {}

template <typename T>
PriorityQueue<T>::PriorityQueue(const PriorityQueue& other)
    : data_(new T[other.capacity_]), capacity_(other.capacity_), size_(other.size_) {
    for (int i = 0; i < size_; ++i) {
        data_[i] = other.data_[i];
    }
}

template <typename T>
PriorityQueue<T>& PriorityQueue<T>::operator=(const PriorityQueue& other) {
    if (this != &other) {
        T* copy = new T[other.capacity_];
        for (int i = 0; i < other.size_; ++i) {
            copy[i] = other.data_[i];
        }
        delete[] data_;
        data_ = copy;
        capacity_ = other.capacity_;
        size_ = other.size_;
    }
    return *this;
}

template <typename T>
PriorityQueue<T>::~PriorityQueue() {
    delete[] data_;
}

template <typename T>
void PriorityQueue<T>::push(const T& value) {
    if (size_ == capacity_) {
        grow();
    }
    data_[size_] = value;       // add at the end
    siftUp(size_);              // move it up to its place
    ++size_;
}

template <typename T>
T PriorityQueue<T>::pop() {
    if (size_ == 0) {
        throw AirportError("The departure queue is empty");
    }
    const T smallest = data_[0];
    data_[0] = data_[size_ - 1];    // move last item to the top
    --size_;
    siftDown(0);                    // push it down to its place
    return smallest;
}

template <typename T>
const T& PriorityQueue<T>::top() const {
    if (size_ == 0) {
        throw AirportError("The departure queue is empty");
    }
    return data_[0];
}

template <typename T>
template <typename Test>
int PriorityQueue<T>::removeIf(Test test) {
    int kept = 0;
    for (int i = 0; i < size_; ++i) {
        if (!test(data_[i])) {
            data_[kept] = data_[i];
            ++kept;
        }
    }
    const int removed = size_ - kept;
    size_ = kept;
    for (int i = size_ / 2 - 1; i >= 0; --i) {     // rebuild heap (Floyd's build-heap)
        siftDown(i);
    }
    return removed;
}

template <typename T>
int PriorityQueue<T>::size() const {
    return size_;
}

template <typename T>
bool PriorityQueue<T>::isEmpty() const {
    return size_ == 0;
}

// ---------------- private helpers ----------------

template <typename T>
void PriorityQueue<T>::grow() {
    capacity_ *= 2;
    T* bigger = new T[capacity_];
    for (int i = 0; i < size_; ++i) {
        bigger[i] = data_[i];
    }
    delete[] data_;
    data_ = bigger;
}

template <typename T>
void PriorityQueue<T>::siftUp(int index) {
    while (index > 0) {
        const int parent = (index - 1) / 2;
        if (!(data_[index] < data_[parent])) {
            break;
        }
        std::swap(data_[index], data_[parent]);
        index = parent;
    }
}

template <typename T>
void PriorityQueue<T>::siftDown(int index) {
    while (true) {
        const int left = 2 * index + 1;
        const int right = 2 * index + 2;
        int smallest = index;
        if (left < size_ && data_[left] < data_[smallest]) {
            smallest = left;
        }
        if (right < size_ && data_[right] < data_[smallest]) {
            smallest = right;
        }
        if (smallest == index) {
            break;
        }
        std::swap(data_[index], data_[smallest]);
        index = smallest;
    }
}
