#ifndef HASH_TABLE_HPP
#define HASH_TABLE_HPP

#include "Node.hpp"

// Node lookup by cafe number.
// Owns inserted Node objects; callers use non-owning Node*.
class HashTable {
public:
    HashTable();
    ~HashTable();

    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    void insert(Node* node);
    Node* find(int number) const;

private:
    int hash(int number) const;

    static constexpr int kTableSize = 101;
    DynamicList<Node*>* buckets_ = nullptr;
};

#endif
