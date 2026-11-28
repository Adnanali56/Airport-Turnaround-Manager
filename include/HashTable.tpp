// HashTable.tpp - template implementation, included at the bottom of HashTable.h.

#ifndef HASHTABLE_TPP
#define HASHTABLE_TPP

#include "Exceptions.h"

#include <sstream>

template <typename K, typename V, typename Hasher>
HashTable<K, V, Hasher>::HashTable(int initialBuckets)
    : buckets_(nullptr), bucketCount_(initialBuckets < 1 ? 1 : initialBuckets), size_(0), hasher_() {
    buckets_ = new LinkedList<KeyValue<K, V>>[bucketCount_];
}

template <typename K, typename V, typename Hasher>
HashTable<K, V, Hasher>::HashTable(const HashTable& other)
    : buckets_(nullptr), bucketCount_(other.bucketCount_), size_(other.size_), hasher_(other.hasher_) {
    buckets_ = new LinkedList<KeyValue<K, V>>[bucketCount_];
    for (int i = 0; i < bucketCount_; ++i) {
        buckets_[i] = other.buckets_[i];     // LinkedList::operator= deep-copies
    }
}

template <typename K, typename V, typename Hasher>
HashTable<K, V, Hasher>& HashTable<K, V, Hasher>::operator=(const HashTable& other) {
    if (this != &other) {
        // Build the new array first so a failed allocation leaves *this intact.
        LinkedList<KeyValue<K, V>>* fresh = new LinkedList<KeyValue<K, V>>[other.bucketCount_];
        for (int i = 0; i < other.bucketCount_; ++i) {
            fresh[i] = other.buckets_[i];
        }
        delete[] buckets_;
        buckets_ = fresh;
        bucketCount_ = other.bucketCount_;
        size_ = other.size_;
        hasher_ = other.hasher_;
    }
    return *this;
}

template <typename K, typename V, typename Hasher>
HashTable<K, V, Hasher>::~HashTable() {
    delete[] buckets_;      // each LinkedList destructor frees its own nodes
}

template <typename K, typename V, typename Hasher>
int HashTable<K, V, Hasher>::indexFor(const K& key) const {
    return static_cast<int>(hasher_(key) % static_cast<std::size_t>(bucketCount_));
}

template <typename K, typename V, typename Hasher>
void HashTable<K, V, Hasher>::insert(const K& key, const V& value) {
    if (contains(key)) {
        std::ostringstream msg;
        msg << key;
        throw DuplicateKeyException(msg.str());
    }
    // Grow before inserting if this insert would push us over the limit.
    if (static_cast<double>(size_ + 1) / bucketCount_ > MAX_LOAD_FACTOR) {
        rehash(bucketCount_ * 2);
    }
    buckets_[indexFor(key)].pushFront(KeyValue<K, V>(key, value));
    ++size_;
}

template <typename K, typename V, typename Hasher>
V* HashTable<K, V, Hasher>::find(const K& key) {
    KeyValue<K, V>* entry = buckets_[indexFor(key)].findFirst(
        [&key](const KeyValue<K, V>& kv) { return kv.getKey() == key; });
    return entry == nullptr ? nullptr : &entry->getValueRef();
}

template <typename K, typename V, typename Hasher>
const V* HashTable<K, V, Hasher>::find(const K& key) const {
    const KeyValue<K, V>* entry = buckets_[indexFor(key)].findFirst(
        [&key](const KeyValue<K, V>& kv) { return kv.getKey() == key; });
    return entry == nullptr ? nullptr : &entry->getValue();
}

template <typename K, typename V, typename Hasher>
const V& HashTable<K, V, Hasher>::at(const K& key) const {
    const V* value = find(key);
    if (value == nullptr) {
        std::ostringstream msg;
        msg << "key " << key;
        throw NotFoundException(msg.str());
    }
    return *value;
}

template <typename K, typename V, typename Hasher>
bool HashTable<K, V, Hasher>::contains(const K& key) const {
    return find(key) != nullptr;
}

template <typename K, typename V, typename Hasher>
bool HashTable<K, V, Hasher>::remove(const K& key) {
    const bool removed = buckets_[indexFor(key)].removeFirst(
        [&key](const KeyValue<K, V>& kv) { return kv.getKey() == key; });
    if (removed) {
        --size_;
    }
    return removed;
}

template <typename K, typename V, typename Hasher>
template <typename Func>
void HashTable<K, V, Hasher>::traverse(Func visit) const {
    for (int i = 0; i < bucketCount_; ++i) {
        buckets_[i].traverse([&visit](const KeyValue<K, V>& kv) {
            visit(kv.getKey(), kv.getValue());
        });
    }
}

template <typename K, typename V, typename Hasher>
std::vector<K> HashTable<K, V, Hasher>::keys() const {
    std::vector<K> out;
    out.reserve(static_cast<std::size_t>(size_));
    traverse([&out](const K& key, const V&) { out.push_back(key); });
    return out;
}

template <typename K, typename V, typename Hasher>
int HashTable<K, V, Hasher>::size() const { return size_; }

template <typename K, typename V, typename Hasher>
bool HashTable<K, V, Hasher>::isEmpty() const { return size_ == 0; }

template <typename K, typename V, typename Hasher>
int HashTable<K, V, Hasher>::bucketCount() const { return bucketCount_; }

template <typename K, typename V, typename Hasher>
double HashTable<K, V, Hasher>::loadFactor() const {
    return static_cast<double>(size_) / bucketCount_;
}

template <typename K, typename V, typename Hasher>
int HashTable<K, V, Hasher>::longestChain() const {
    int longest = 0;
    for (int i = 0; i < bucketCount_; ++i) {
        if (buckets_[i].size() > longest) {
            longest = buckets_[i].size();
        }
    }
    return longest;
}

template <typename K, typename V, typename Hasher>
void HashTable<K, V, Hasher>::clear() {
    for (int i = 0; i < bucketCount_; ++i) {
        buckets_[i].clear();
    }
    size_ = 0;
}

template <typename K, typename V, typename Hasher>
void HashTable<K, V, Hasher>::rehash(int newBucketCount) {
    LinkedList<KeyValue<K, V>>* old = buckets_;
    const int oldCount = bucketCount_;

    buckets_ = new LinkedList<KeyValue<K, V>>[newBucketCount];
    bucketCount_ = newBucketCount;

    // Every key must move: its bucket index depends on bucketCount_.
    for (int i = 0; i < oldCount; ++i) {
        old[i].traverse([this](const KeyValue<K, V>& kv) {
            buckets_[indexFor(kv.getKey())].pushFront(kv);
        });
    }
    delete[] old;
}

#endif // HASHTABLE_TPP
