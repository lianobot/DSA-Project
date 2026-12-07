#include "Ranking.h"

namespace {

// Compare students according to ranking rules
bool comesFirst(const Student* a, const Student* b) {
    if (a->degree != b->degree) {
        return a->degree > b->degree;
    }

    return a->id <= b->id;
}

// Merge two sorted halves
void merge(Student** items, Student** temp,
           int left, int mid, int right) {

    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        if (comesFirst(items[i], items[j])) {
            temp[k++] = items[i++];
        } else {
            temp[k++] = items[j++];
        }
    }

    // Copy remaining elements from left half
    while (i <= mid) {
        temp[k++] = items[i++];
    }

    // Copy remaining elements from right half
    while (j <= right) {
        temp[k++] = items[j++];
    }

    // Copy merged elements back to original array
    for (int p = left; p <= right; p++) {
        items[p] = temp[p];
    }
}

// Recursively divide and sort the array
void sortRange(Student** items, Student** temp,
               int left, int right) {

    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;

    sortRange(items, temp, left, mid);
    sortRange(items, temp, mid + 1, right);

    merge(items, temp, left, mid, right);
}

}

// Sort student pointers using merge sort
void mergeSortByDegree(Student** items, int n) {

    if (items == nullptr || n <= 1) {
        return;
    }

    Student** temp = new Student*[n];

    sortRange(items, temp, 0, n - 1);

    delete[] temp;
}

// Build and return a ranked array of students
Student** rankByDegree(const LinkedList& list, int& count) {

    count = list.size();

    if (count == 0) {
        return nullptr;
    }

    Student** items = new Student*[count];

    LinkedList::Node* current = list.head();
    int i = 0;

    while (current != nullptr) {
        items[i++] = &current->data;
        current = current->next;
    }

    mergeSortByDegree(items, count);

    return items;
}