#pragma once

#include <string>

template <typename K, typename V>
struct HashNode {
    K key;
    V value;
    HashNode<K, V> *next;

    HashNode(const K &k, const V &v) {
        key = k;
        value = v;
        next = nullptr;
    }
};

template <typename K, typename V>
class HashMap {
private:
    HashNode<K, V> **table;
    size_t capacity;
    size_t currentSize;

    size_t hashKey(const size_t &key) const {
        return key % capacity;
    }

    size_t hashKey(const std::string &key) const {
        size_t hash = 0;
        for (size_t i = 0; i < key.length(); i++) {
            hash = (hash * 31 + static_cast<size_t>(key[i])) % capacity;
        }
        return hash;
    }

public:
    HashMap(size_t cap = 101) {
        capacity = cap;
        currentSize = 0;
        table = new HashNode<K, V>*[capacity];
        for (size_t i = 0; i < capacity; i++) {
            table[i] = nullptr;
        }
    }

    ~HashMap() {
        clear();
        delete[] table;
    }

    void clear() {
        for (size_t i = 0; i < capacity; i++) {
            HashNode<K, V> *cur = table[i];
            while (cur != nullptr) {
                HashNode<K, V> *temp = cur;
                cur = cur->next;
                delete temp;
            }
            table[i] = nullptr;
        }
        currentSize = 0;
    }

    void put(const K &key, const V &value) {
        size_t index = hashKey(key);
        HashNode<K, V> *cur = table[index];

        while (cur != nullptr) {
            if (cur->key == key) {
                cur->value = value;
                return;
            }
            cur = cur->next;
        }

        HashNode<K, V> *newNode = new HashNode<K, V>(key, value);
        newNode->next = table[index];
        table[index] = newNode;
        currentSize++;
    }

    bool get(const K &key, V &outValue) const {
        size_t index = hashKey(key);
        HashNode<K, V> *cur = table[index];

        while (cur != nullptr) {
            if (cur->key == key) {
                outValue = cur->value;
                return true;
            }
            cur = cur->next;
        }
        return false;
    }

    bool containsKey(const K &key) const {
        size_t index = hashKey(key);
        HashNode<K, V> *cur = table[index];

        while (cur != nullptr) {
            if (cur->key == key) {
                return true;
            }
            cur = cur->next;
        }
        return false;
    }

    bool remove(const K &key) {
        size_t index = hashKey(key);
        HashNode<K, V> *cur = table[index];
        HashNode<K, V> *prev = nullptr;

        while (cur != nullptr) {
            if (cur->key == key) {
                if (prev == nullptr) {
                    table[index] = cur->next;
                } else {
                    prev->next = cur->next;
                }
                delete cur;
                currentSize--;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }

    size_t size() const {
        return currentSize;
    }
};


