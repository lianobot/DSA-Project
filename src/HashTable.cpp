#include "HashTable.h"

// OWNER: Member 2. STUB - replace each body. Contracts are in HashTable.h.

HashTable::HashTable(int bucketCount) : buckets_(nullptr), bucketCount_(bucketCount < 1 ? 1 : bucketCount), count_(0) {
    // allocate array of chain head pointers
    buckets_ = new Node*[bucketCount_];

    // initialize every bucket head to nullptr
    for (int i = 0; i < bucketCount_; ++i) {
        buckets_[i] = nullptr;
    }
}

HashTable::~HashTable() {
    // TODO: delete every chain node, then delete[] buckets_ (do NOT delete the Students)
}

bool HashTable::insert(Student* s) {
    (void)s;
    return false;  // TODO
}

Student* HashTable::find(int id) const {
    (void)id;
    return nullptr;  // TODO
}

int HashTable::size() const {
    // return total number of students stored in the table
    return count_;
}

int HashTable::bucketOf(int id) const {
    int b = id % bucketCount_;
    if (b < 0) {
        b += bucketCount_;
    }
    return b;
}

int HashTable::bucketLength(int b) const {
    (void)b;
    return 0;  // TODO
}
