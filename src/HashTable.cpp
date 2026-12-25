#include "HashTable.hpp"

HashTable::HashTable()
    : buckets_(new DynamicList<Node*>[kTableSize]) {
}

HashTable::~HashTable() {
    if (buckets_ == nullptr) {
        return;
    }

    for (int i = 0; i < kTableSize; ++i) {
        for (DynamicList<Node*>::Item* item = buckets_[i].head();
             item != nullptr;
             item = item->next) {
            delete item->value;
        }
    }

    delete[] buckets_;
    buckets_ = nullptr;
}

void HashTable::insert(Node* node) {
    if (node == nullptr) {
        return;
    }

    int index = hash(node->number);

    // Reject duplicates defensively; the table owns node, so free it.
    for (DynamicList<Node*>::Item* item = buckets_[index].head();
         item != nullptr;
         item = item->next) {
        if (item->value != nullptr && item->value->number == node->number) {
            delete node;
            return;
        }
    }

    buckets_[index].pushBack(node);
}

Node* HashTable::find(int number) const {
    int index = hash(number);

    for (DynamicList<Node*>::Item* item = buckets_[index].head();
         item != nullptr;
         item = item->next) {
        if (item->value != nullptr && item->value->number == number) {
            return item->value;
        }
    }

    return nullptr;
}

int HashTable::hash(int number) const {
    // Convert to unsigned so negative cafe numbers still map to [0, tableSize).
    unsigned int value = static_cast<unsigned int>(number);
    return static_cast<int>(value % static_cast<unsigned int>(kTableSize));
}
