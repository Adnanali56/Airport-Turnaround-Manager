// HashTable.h
// Custom hash table template using separate chaining.
//
// CASCADING TEMPLATE: the bucket array is
//     LinkedList< KeyValue<K, V> >*
// i.e. a template (HashTable) that contains a template (LinkedList) whose
// element type is another template (KeyValue).
//
// Used by Airport as HashTable<std::string, TransportItem*> so that a flight
// can be found by its flight number in O(1) average time.
//
// When the load factor (size / buckets) exceeds 0.75 the table doubles its
// bucket count and re-inserts every entry (rehash), which keeps chains short.
//
// Complexity (n = entries, b = buckets, load factor a = n / b):
//   insert / find / remove ...... O(1 + a) average, O(n) worst case
//   rehash ...................... O(n)
//   traverse .................... O(n + b)

#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "KeyValue.h"
#include "LinkedList.h"

#include <cstddef>
#include <functional>
#include <string>
#include <vector>

// Default hasher: defers to std::hash.
template <typename K>
struct KeyHasher {
    std::size_t operator()(const K& key) const { return std::hash<K>{}(key); }
};

// Specialisation for strings: our own djb2 hash (hash * 33 + c).
template <>
struct KeyHasher<std::string> {
    std::size_t operator()(const std::string& key) const {
        std::size_t hash = 5381;
        for (unsigned char c : key) {
            hash = ((hash << 5) + hash) + c;
        }
        return hash;
    }
};

template <typename K, typename V, typename Hasher = KeyHasher<K>>
class HashTable {
public:
    explicit HashTable(int initialBuckets = 16);
    HashTable(const HashTable& other);               // deep copy of buckets
    HashTable& operator=(const HashTable& other);
    ~HashTable();

    // Throws DuplicateKeyException if the key already exists.
    void insert(const K& key, const V& value);

    // Return pointer to the stored value, or nullptr if missing.
    V* find(const K& key);
    const V* find(const K& key) const;

    // Like find, but throws NotFoundException when the key is missing.
    const V& at(const K& key) const;

    bool contains(const K& key) const;
    bool remove(const K& key);

    // visit(const K&, const V&) is called for every entry (bucket order).
    template <typename Func>
    void traverse(Func visit) const;

    std::vector<K> keys() const;

    int size() const;
    bool isEmpty() const;
    int bucketCount() const;
    double loadFactor() const;
    int longestChain() const;      // useful for explaining collisions
    void clear();

private:
    static constexpr double MAX_LOAD_FACTOR = 0.75;

    LinkedList<KeyValue<K, V>>* buckets_;
    int bucketCount_;
    int size_;
    Hasher hasher_;

    int indexFor(const K& key) const;
    void rehash(int newBucketCount);
};

#include "HashTable.tpp"

#endif // HASHTABLE_H
