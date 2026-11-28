// KeyValue.h
// A small templated key/value record. HashTable<K, V> stores its entries as
// LinkedList<KeyValue<K, V>> buckets, which is the project's cascading
// template: a template (HashTable) containing a template (LinkedList) of a
// template (KeyValue).

#ifndef KEYVALUE_H
#define KEYVALUE_H

template <typename K, typename V>
class KeyValue {
public:
    KeyValue() : key_(), value_() {}
    KeyValue(const K& key, const V& value) : key_(key), value_(value) {}

    const K& getKey() const { return key_; }
    const V& getValue() const { return value_; }
    V& getValueRef() { return value_; }            // used by HashTable::find
    void setValue(const V& value) { value_ = value; }

    // Two entries are equal when their keys are equal.
    bool operator==(const KeyValue& other) const { return key_ == other.key_; }

private:
    K key_;
    V value_;
};

#endif // KEYVALUE_H
