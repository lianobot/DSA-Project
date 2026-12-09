#include "LinkedList.h"

// COMPONENT 1 - singly linked list with a tail pointer. Contracts are in LinkedList.h.
// The list owns every Student: each one lives inside a heap Node that never moves,
// so Student* values handed out stay valid until the list is destroyed.

LinkedList::LinkedList() : head_(nullptr), tail_(nullptr), count_(0) {}

LinkedList::~LinkedList() {
    // walk the list and delete every node (this also frees the Student inside it)
    Node* curr = head_;
    while (curr != nullptr) {
        Node* nextNode = curr->next;
        delete curr;
        curr = nextNode;
    }
    head_ = nullptr;
    tail_ = nullptr;
    count_ = 0;
}

bool LinkedList::insert(const Student& s) {
    // reject a duplicate id: O(n) scan
    if (findById(s.id) != nullptr) {
        return false;
    }
    insertUnchecked(s);
    return true;
}

Student* LinkedList::insertUnchecked(const Student& s) {
    // new node holds a COPY of s and goes at the tail, so insertion order is preserved
    Node* newNode = new Node;
    newNode->data = s;
    newNode->next = nullptr;

    if (tail_ == nullptr) {      // list was empty
        head_ = newNode;
    }
    else {
        tail_->next = newNode;
    }
    tail_ = newNode;
    ++count_;

    return &newNode->data;
}

Student* LinkedList::findById(int id) const {
    // linear scan
    Node* curr = head_;
    while (curr != nullptr) {
        if (curr->data.id == id) {
            return &curr->data;
        }
        curr = curr->next;
    }
    return nullptr;
}

int LinkedList::size() const {
    return count_;
}

Student* LinkedList::at(int index) const {
    if (index < 0 || index >= count_) {
        return nullptr;
    }
    Node* curr = head_;
    for (int i = 0; i < index; ++i) {
        curr = curr->next;
    }
    return &curr->data;
}

LinkedList::Node* LinkedList::head() const {
    return head_;
}