// hashtable.h - string key -> value, separate chaining
//   buckets_ is an array of MY LinkedLists (a template inside a template).
//   Two keys with the same index share one bucket list (a collision).
//
//   insert / find / remove ... O(1) average, O(n) worst
//   rehash ................... O(n), rare -> O(1) amortised per insert
#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <string>

#include "common.h"
#include "linkedlist.h"

template <typename V>
class HashTable {
public:
    explicit HashTable(const int bucketCount = 16);
    HashTable(const HashTable& other);                  // Rule of Three
    HashTable& operator=(const HashTable& other);
    ~HashTable();

    void insert(const std::string& key, const V& value);    // throws DuplicateError
    V* find(const std::string& key);                        // nullptr if missing
    const V* find(const std::string& key) const;
    bool contains(const std::string& key) const;
    bool remove(const std::string& key);

    template <typename Action>
    void forEach(Action action) const;                      // action(key, value)

    int size() const;
    int bucketCount() const;
    double loadFactor() const;
    int longestChain() const;

private:
    struct Entry {
        std::string key;
        V value;
    };

    static constexpr double MAX_LOAD_FACTOR = 0.75;

    LinkedList<Entry>* buckets_;    // array of linked lists
    int bucketCount_;
    int size_;

    static unsigned long hashOf(const std::string& key);    // djb2
    int indexFor(const std::string& key) const;
    void rehash(const int newBucketCount);
};

#include "hashtable.tpp"

#endif
