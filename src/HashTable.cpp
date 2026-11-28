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
    // check that bucket array is allocated
    if (buckets_ != nullptr) {
        // walk each bucket chain and delete only the nodes, not the students
        for (int i = 0; i < bucketCount_; ++i) {
            Node* curr = buckets_[i];
            while (curr != nullptr) {
                Node* nextNode = curr->next;
                delete curr;
                curr = nextNode;
            }
        }
        // free the bucket pointer array
        delete[] buckets_;
        buckets_ = nullptr;
    }
    count_ = 0;
}

bool HashTable::insert(Student* s) {
    // reject null student pointer
    if (s == nullptr) {
        return false;
    }

    // find target bucket index for student id
    int b = bucketOf(s->id);

    // check bucket chain for duplicate id
    Node* curr = buckets_[b];
    while (curr != nullptr) {
        if (curr->student->id == s->id) {
            return false;
        }
        curr = curr->next;
    }

    // allocate new node and insert at the head of bucket chain
    Node* newNode = new Node;
    newNode->student = s;
    newNode->next = buckets_[b];
    buckets_[b] = newNode;
    count_++;

    return true;
}

Student* HashTable::find(int id) const {
    // find target bucket index for id
    int b = bucketOf(id);

    // walk the linked list chain in bucket b
    Node* curr = buckets_[b];
    while (curr != nullptr) {
        if (curr->student != nullptr && curr->student->id == id) {
            return curr->student;
        }
        curr = curr->next;
    }

    // return nullptr if id is not found
    return nullptr;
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
    // return 0 if bucket index is out of range
    if (b < 0 || b >= bucketCount_) {
        return 0;
    }

    // walk the linked list in bucket b and count nodes
    int len = 0;
    Node* curr = buckets_[b];
    while (curr != nullptr) {
        len++;
        curr = curr->next;
    }

    return len;
}
