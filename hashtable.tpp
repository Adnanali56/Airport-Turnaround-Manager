// hashtable.tpp - HashTable<V> function bodies (included at the bottom of hashtable.h)

template <typename V>
HashTable<V>::HashTable(const int bucketCount)
    : buckets_(nullptr), bucketCount_(bucketCount < 1 ? 1 : bucketCount), size_(0) {
    buckets_ = new LinkedList<Entry>[bucketCount_];
}

template <typename V>
HashTable<V>::HashTable(const HashTable& other)
    : buckets_(new LinkedList<Entry>[other.bucketCount_]),
      bucketCount_(other.bucketCount_), size_(other.size_) {
    for (int i = 0; i < bucketCount_; ++i) {
        buckets_[i] = other.buckets_[i];             // LinkedList deep copy
    }
}

template <typename V>
HashTable<V>& HashTable<V>::operator=(const HashTable& other) {
    if (this != &other) {
        LinkedList<Entry>* copy = new LinkedList<Entry>[other.bucketCount_];
        for (int i = 0; i < other.bucketCount_; ++i) {
            copy[i] = other.buckets_[i];
        }
        delete[] buckets_;
        buckets_ = copy;
        bucketCount_ = other.bucketCount_;
        size_ = other.size_;
    }
    return *this;
}

template <typename V>
HashTable<V>::~HashTable() {
    delete[] buckets_;          // each LinkedList frees its own nodes
}

// Grows (doubles) when the table would be more than 75% full.
template <typename V>
void HashTable<V>::insert(const std::string& key, const V& value) {
    if (contains(key)) {
        throw DuplicateError(key);
    }
    if (static_cast<double>(size_ + 1) / bucketCount_ > MAX_LOAD_FACTOR) {
        rehash(bucketCount_ * 2);
    }
    buckets_[indexFor(key)].pushFront(Entry{key, value});
    ++size_;
}

// Go to ONE bucket and search only its short list.
template <typename V>
V* HashTable<V>::find(const std::string& key) {
    Entry* entry = buckets_[indexFor(key)].findIf(
        [&key](const Entry& e) { return e.key == key; });
    return entry == nullptr ? nullptr : &entry->value;
}

template <typename V>
const V* HashTable<V>::find(const std::string& key) const {
    const Entry* entry = buckets_[indexFor(key)].findIf(
        [&key](const Entry& e) { return e.key == key; });
    return entry == nullptr ? nullptr : &entry->value;
}

template <typename V>
bool HashTable<V>::contains(const std::string& key) const {
    return find(key) != nullptr;
}

template <typename V>
bool HashTable<V>::remove(const std::string& key) {
    const int removed = buckets_[indexFor(key)].removeIf(
        [&key](const Entry& e) { return e.key == key; });
    size_ -= removed;
    return removed > 0;
}

template <typename V>
template <typename Action>
void HashTable<V>::forEach(Action action) const {
    for (int i = 0; i < bucketCount_; ++i) {
        buckets_[i].forEach([&action](const Entry& e) { action(e.key, e.value); });
    }
}

template <typename V>
int HashTable<V>::size() const {
    return size_;
}

template <typename V>
int HashTable<V>::bucketCount() const {
    return bucketCount_;
}

template <typename V>
double HashTable<V>::loadFactor() const {
    return static_cast<double>(size_) / bucketCount_;
}

template <typename V>
int HashTable<V>::longestChain() const {
    int longest = 0;
    for (int i = 0; i < bucketCount_; ++i) {
        if (buckets_[i].size() > longest) {
            longest = buckets_[i].size();
        }
    }
    return longest;
}

// djb2 hash: start at 5381, for each character: hash = hash * 33 + character
template <typename V>
unsigned long HashTable<V>::hashOf(const std::string& key) {
    unsigned long hash = 5381;
    for (const char c : key) {
        hash = hash * 33 + static_cast<unsigned char>(c);
    }
    return hash;
}

template <typename V>
int HashTable<V>::indexFor(const std::string& key) const {
    return static_cast<int>(hashOf(key) % bucketCount_);
}

// Make a bigger array and put EVERY entry back in.
// The index changes because % now uses the new bucket count.
template <typename V>
void HashTable<V>::rehash(const int newBucketCount) {
    LinkedList<Entry>* oldBuckets = buckets_;
    const int oldCount = bucketCount_;
    buckets_ = new LinkedList<Entry>[newBucketCount];
    bucketCount_ = newBucketCount;
    for (int i = 0; i < oldCount; ++i) {
        oldBuckets[i].forEach([this](const Entry& e) {
            buckets_[indexFor(e.key)].pushFront(e);
        });
    }
    delete[] oldBuckets;
}
